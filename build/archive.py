from defs import OS, Target

from pathlib import Path
import shutil

def archive(target: Target, folder: Path, out: Path) -> Path:
    if target.os == OS.Windows:
        archive_path = shutil.make_archive(str(out), "zip", root_dir=str(folder))
    else:
        archive_path = shutil.make_archive(str(out), "gztar", root_dir=str(folder))

    return Path(archive_path)
