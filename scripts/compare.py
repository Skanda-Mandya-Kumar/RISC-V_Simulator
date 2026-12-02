import json,subprocess,sys,os
from pathlib import Path
root=Path(__file__).resolve().parents[1]
env=dict(os.environ,PYTHONPATH=str(root/'python'))
for p in sorted((root/'examples').glob('*.hex')):
    a=json.loads(subprocess.check_output([sys.executable,'-m','rv32',str(p)],env=env))
    b=json.loads(subprocess.check_output([sys.argv[1],str(p)]))
    assert a==b,(p,a,b)
    print(p.name,'PASS')
