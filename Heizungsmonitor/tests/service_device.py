"""Read-only smoke test for the local dashboard, histories, coding view and SD."""
import argparse
import gzip
import datetime
import hashlib
import http.client
import json
import pathlib
import struct
import time

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("host")
parser.add_argument("--version", default="2.3.5", help="Expected installed firmware version")
parser.add_argument("--csv", type=pathlib.Path, help="Compare the matching UTC day with a saved CSV")
parser.add_argument("--append-csv", type=pathlib.Path, help="Verify the original prefix of a day still being recorded")
parser.add_argument("--boot", type=int, help="Check one offline boot file for both Govee channels")
parser.add_argument("--room-segment", type=pathlib.Path, help="Check retained Govee values against a LittleFS backup")
args = parser.parse_args()


def fetch(path):
    for attempt in range(3):
        conn = http.client.HTTPConnection(args.host, timeout=8)
        try:
            conn.request("GET", path, headers={"Accept-Encoding": "gzip", "Connection": "close"})
            response = conn.getresponse()
            body = response.read()
            assert response.status == 200, (path, response.status)
            if response.getheader("Content-Encoding") == "gzip":
                body = gzip.decompress(body)
            print(path, len(body), "bytes", flush=True)
            return body
        except (OSError, http.client.HTTPException) as error:
            print(path, "attempt", attempt + 1, str(error), flush=True)
            if attempt == 2:
                raise
            time.sleep(1)
        finally:
            conn.close()


def csv_body(date, required=None):
    day = int(datetime.datetime.fromisoformat(date).replace(tzinfo=datetime.UTC).timestamp())
    entries = json.loads(fetch('/api/sd/days?first=' + str(day) + '&days=1'))
    assert entries and entries[0][0] == day
    size = required if required is not None else entries[0][1]
    assert entries[0][1] >= size
    result = bytearray()
    for offset in range(0, size, 8192):
        count = min(8192, size-offset)
        chunk = fetch(f'/api/export?date={date}&offset={offset}&bytes={count}')
        assert len(chunk) == count
        result.extend(chunk)
    return bytes(result)


initial = json.loads(fetch("/api/system"))
assert initial["version"] == args.version
assert len(initial["probes"]) == 2 and len(initial["writes"]) >= 3
page=fetch("/");assert b'code-panel' in page or b'dashboard-bootstrap' in page
fields = json.loads(fetch("/api/hardware"))["fields"]
assert len(fields) >= 24
assert not any(f["address"] in ["0x0808", "0x083E"] for f in fields)
assert len(json.loads(fetch("/api/codes/docs"))["codes"]) == 88
assert json.loads(fetch("/api/control"))["writes_enabled"] is False
codes = json.loads(fetch("/api/codes"))
assert len(codes["values"]) == 133
if initial["sd"]:
    json.loads(fetch("/api/codes/previous"))
room = json.loads(fetch("/api/room/history"))["rows"]
assert all(a[0] < b[0] for a, b in zip(room, room[1:]))
print("history rows", len(room), "first and last", room[:1], room[-1:], flush=True)
if args.room_segment:
    points = list(struct.iter_unpack("<IhH", args.room_segment.read_bytes()))
    live = {t: (temp, rh) for t, temp, rh in room}
    assert points and all(live.get(t) == (temp, rh) for t, temp, rh in points)
    print("identical historical room readings", len(points), flush=True)
if args.boot:
    body = fetch("/api/export?boot=" + str(args.boot))
    assert b"room_temperature" in body and b"room_humidity" in body
if args.csv:
    body = csv_body(args.csv.stem)
    assert body == args.csv.read_bytes()
    print("identical historical CSV, sha256", hashlib.sha256(body).hexdigest(), flush=True)
if args.append_csv:
    saved = args.append_csv.read_bytes()
    body = csv_body(args.append_csv.stem, len(saved))
    assert body.startswith(saved)
    print("verified original prefix bytes", len(saved), flush=True)
final = json.loads(fetch("/api/system"))
assert final["boots"] == initial["boots"] and final["up"] >= initial["up"]
print({key: final[key] for key in ("up", "heap", "minHeap", "writes", "queue", "disconnects")})
