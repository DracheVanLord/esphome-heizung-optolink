"""Validate the offline page assets without building firmware."""
import base64
import gzip
import hashlib
import importlib.util
import json
from pathlib import Path
import sys

project = Path(__file__).resolve().parent.parent
spec = importlib.util.spec_from_file_location('embed', project / 'tools/embed_dashboard.py')
embed = importlib.util.module_from_spec(spec)
spec.loader.exec_module(embed)
page = embed.build_page(project)
fields = embed.catalog(project)
assert len(fields) == len({f['address'] for f in fields})
assert [f['id'] for f in fields] == list(range(len(fields)))
assert next(f for f in fields if f['address'] == '0x0802')['name'] == 'Kesseltemperatur'
assert next(f for f in fields if f['address'] == '0x0842')['binary']
assert not next(f for f in fields if f['address'] == '0x2301')['binary']
assert '/*BUILD:heating-catalog*/[]' not in page['app'].decode()
assert gzip.decompress(page['packed']) == page['document']
assert page['version'] == hashlib.sha256(page['document'] + page['packed']).hexdigest()[:20]
assert len(page['shell']) <= 6144
assert len(embed.compress(page['shell'])) < 14000
for body in (page['document'], page['packed']):
    chunks = [body[i:i+embed.PART_BYTES] for i in range(0, len(body), embed.PART_BYTES)]
    assert max(map(len, chunks)) <= 6144 and b''.join(chunks) == body
assert embed.build_page(project) == page
if '--fixture' in sys.argv:
    print(json.dumps({key: base64.b64encode(page[key]).decode() for key in ('app', 'document', 'packed')} |
                     dict(loader=page['loader'], version=page['version'], partBytes=embed.PART_BYTES)))
else:
    print('Offline shell, complete heating catalog and reproducible asset framing passed.')
