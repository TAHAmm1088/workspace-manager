from pathlib import Path
import subprocess

cases = sorted(Path('tests').rglob('*.in'))
if not cases:
    raise SystemExit('Missing fixtures')
for case in cases:
    result = subprocess.run(['./workspace', 'data/tables.csv', 'data/students.csv'], input=case.read_text(), text=True,
                            capture_output=True, check=True, timeout=8)
    if result.stdout != case.with_suffix('.out').read_text():
        raise SystemExit(f'Output mismatch in {case}')
    print('PASS', case)
