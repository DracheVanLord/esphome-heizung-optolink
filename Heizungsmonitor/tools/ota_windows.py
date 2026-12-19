"""Sign the app from a trusted Actions download on this Windows PC."""
from pathlib import Path
import tempfile, subprocess, zipfile, tkinter as tk
from tkinter import filedialog, messagebox

def prepare(archive, output):
    with tempfile.TemporaryDirectory() as tmp, zipfile.ZipFile(archive) as z:
        for name, limit in [('firmware.bin',0x1e0000),('SHA256SUMS.txt',4096)]:
            if z.getinfo(name).file_size > limit:
                raise ValueError('Datei ist zu groß.')
            (Path(tmp)/name).write_bytes(z.read(name))
        subprocess.run(['node',str(Path(__file__).with_name('ota_sign.mjs')),'sign',
                        str(Path(tmp)/'firmware.bin'),str(output)],check=True)

if __name__=='__main__':
    root=tk.Tk()
    root.withdraw()
    archive=filedialog.askopenfilename(title='Vertrauenswürdiges GitHub-Artefakt wählen',filetypes=[('Dashboard ZIP','*.zip')])
    if not archive:raise SystemExit()
    output=Path(archive).with_suffix('.hmota')
    if not messagebox.askyesno('Update freigeben',f'{Path(archive).name}\n\nStammt diese Datei aus deinem geprüften GitHub-Build? Die Signatur erlaubt die Installation auf deinem ESP.'):
        raise SystemExit()
    try:
        if output.exists(): raise ValueError('Zieldatei existiert bereits. Bitte die ZIP-Datei umbenennen.')
        prepare(archive,output)
        messagebox.showinfo('Signiert',f'{output}\n\nIm Dashboard anmelden und unter „Firmware über WLAN aktualisieren“ auswählen.')
    except Exception as exc:
        messagebox.showerror('Signieren fehlgeschlagen',str(exc))
        raise SystemExit(1)
