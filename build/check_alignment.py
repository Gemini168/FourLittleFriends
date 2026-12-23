"""Guard against a PE linker silently realigning the desktop arrays."""
import re, subprocess, sys
from pathlib import Path

exe, asm, link_map = sys.argv[1:]
symbols = {k: int(x, 16) for x, k in re.findall(
    r'^\s*(0x[0-9a-f]+)\s+(\w+)\s*$', Path(link_map).read_text(), re.M)}
variables = re.findall(r'\.comm\s+(\w+),\d+,(\d+)', Path(asm).read_text())
bad_symbols = [name for name, a in variables
               if name not in symbols or symbols[name] % int(a)]
code = subprocess.check_output(['objdump', '-d', exe], text=True)
targets = re.findall(r'\b(?:movaps|movapd|movdqa)\s+[^\n#]+#\s+(0x[0-9a-f]+)', code)
bad_vectors = [x for x in targets if int(x, 16) % 16]
if not variables or 'facing' not in symbols or 'pos' not in symbols:
    sys.exit('Expected assembly or linker map entries are missing.')
print(f'Alignment: {len(variables)} data symbols, {len(targets)} direct aligned vector accesses.')
if bad_symbols or bad_vectors:
    sys.exit(f'Invalid alignment: {len(bad_symbols)} variables, {len(bad_vectors)} vector accesses. '
             f'Examples: {bad_symbols[:4]} {bad_vectors[:4]}')
