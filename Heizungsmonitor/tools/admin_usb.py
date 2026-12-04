"""Local masked password setup/recovery; never puts credentials on the LAN."""
import time
import threading
import tkinter as tk
from tkinter import ttk, messagebox
import serial
from serial.tools import list_ports


def exchange(port, password=None, reset=False):
    with serial.Serial() as device:
        device.port = port
        device.baudrate = 115200
        device.timeout = .2
        device.dtr = False
        device.rts = False
        device.open()

        def command(text, accepted, timeout=40):
            device.write((text + '\n').encode('ascii'))
            deadline = time.monotonic() + timeout
            while time.monotonic() < deadline:
                line = device.readline().decode('ascii', errors='ignore').strip()
                if line in accepted:
                    return line
                if line.startswith('HM-AUTH ERROR'):
                    raise RuntimeError('Der ESP hat die Änderung abgelehnt.')
            raise RuntimeError('Keine passende Antwort. Ist Firmware 2.4 installiert und der serielle Monitor geschlossen?')

        # Opening some USB bridges resets the board. Retry only the read-only status.
        status = None
        for _ in range(3):
            try:
                status = command('HM-AUTH STATUS', ['HM-AUTH CONFIGURED', 'HM-AUTH UNCONFIGURED'], 5)
                break
            except RuntimeError:
                pass
        if not status:
            raise RuntimeError('ESP nicht erreichbar oder Firmware ohne Passwortfunktion.')
        if reset:
            command('HM-AUTH RESET', ['HM-AUTH CONFIRM RESET'])
            command('HM-AUTH CONFIRM RESET', ['HM-AUTH OK RESET'])
        elif status == 'HM-AUTH CONFIGURED':
            raise RuntimeError('Ein Passwort ist schon eingerichtet. Im Browser ändern oder ausdrücklich zurücksetzen.')
        if password is not None:
            command('HM-AUTH SET ' + password.encode('utf-8').hex(), ['HM-AUTH OK SET'], 120)


def main():
    app = tk.Tk()
    app.title('Heizungsmonitor – Passwort lokal einrichten')
    app.resizable(False, False)
    panel = ttk.Frame(app, padding=24)
    panel.grid()
    ttk.Label(panel, text='Welches Administrationspasswort möchtest du verwenden?', wraplength=430).grid(row=0, column=0, columnspan=2, pady=(0, 15), sticky='w')
    ttk.Label(panel, text='ESP per USB, seriellen Monitor schließen.').grid(row=1, column=0, columnspan=2, sticky='w')
    ports = [p.device for p in list_ports.comports()]
    selected = tk.StringVar(value=ports[0] if len(ports) == 1 else '')
    ttk.Label(panel, text='USB-Anschluss').grid(row=2, column=0, sticky='w', pady=8)
    ttk.Combobox(panel, values=ports, textvariable=selected, state='readonly', width=25).grid(row=2, column=1)
    fields = []
    for row, label in [(3, 'Neues Passwort'), (4, 'Passwort wiederholen')]:
        ttk.Label(panel, text=label).grid(row=row, column=0, sticky='w', pady=8)
        entry = ttk.Entry(panel, show='•', width=30)
        entry.grid(row=row, column=1)
        fields.append(entry)
    show = tk.BooleanVar()
    ttk.Checkbutton(panel, text='Passwort anzeigen', variable=show, command=lambda: [e.configure(show='' if show.get() else '•') for e in fields]).grid(row=5, column=1, sticky='w')
    status = tk.StringVar(value='12 bis 128 UTF-8-Bytes. Keine Eingabe wird protokolliert.')
    ttk.Label(panel, textvariable=status, wraplength=430).grid(row=7, column=0, columnspan=2, pady=12)

    def run(reset):
        if not selected.get():
            messagebox.showerror('USB', 'Bitte einen USB-Anschluss auswählen.'); return
        password = fields[0].get()
        if not 12 <= len(password.encode('utf-8')) <= 128 or '\x00' in password or password != fields[1].get():
            messagebox.showerror('Passwort', 'Bitte 12 bis 128 UTF-8-Bytes verwenden und identisch wiederholen.'); return
        if reset and not messagebox.askyesno('Passwort wiederherstellen', 'Nur das Administrationspasswort zurücksetzen und alle Sitzungen abmelden? Messdaten, WLAN und Kalibrierungen bleiben erhalten.'):
            return
        for b in buttons: b.configure(state='disabled')
        for e in fields: e.delete(0, 'end')
        status.set('Passwort wird direkt über USB gespeichert …')
        port = selected.get()

        def finished(error):
            status.set(error or 'Passwort gespeichert. Du kannst dich jetzt auf der lokalen Website anmelden.')
            for b in buttons: b.configure(state='normal')

        def worker():
            error = None
            try: exchange(port, password, reset)
            except Exception as exc: error = str(exc)
            app.after(0, finished, error)
        threading.Thread(target=worker, daemon=True).start()

    buttons = [ttk.Button(panel, text='Erstes Passwort speichern', command=lambda: run(False)),
               ttk.Button(panel, text='Passwort vergessen: ersetzen', command=lambda: run(True))]
    for i, button in enumerate(buttons): button.grid(row=6, column=i, padx=6, pady=15)
    app.mainloop()


if __name__ == '__main__':
    main()
