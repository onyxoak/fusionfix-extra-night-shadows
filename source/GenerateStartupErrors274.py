"""Maintain the safe catalog of compile-time startup refusal codes."""
from pathlib import Path
import argparse,re,sys

root=Path(__file__).resolve().parent
header=root/'StartupErrorCodes129.hpp'
token=re.compile(r'"([A-Za-z0-9_]+)"')
old=set(token.findall(header.read_text(encoding='utf-8-sig')))
required={}
for path in sorted(root.rglob('*')):
    if not path.is_file() or path.suffix not in ['.inc','.hpp','.cpp']:continue
    rel=path.relative_to(root)
    if len(rel.parts)>1 and rel.parts[0]!='core':continue
    text=path.read_text(encoding='utf-8-sig')
    codes=re.findall(r'Require(?:NativeRange129)?\([^;]*?,\s*"([A-Za-z0-9_]+)"\s*\)',text)
    codes+=re.findall(r'throw std::(?:runtime_error|logic_error)\("([A-Za-z0-9_]+)"\)',text)
    for code in codes:
        if len(code)<=96:required.setdefault(code,[]).append(rel.as_posix())
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--check',action='store_true')
args=parser.parse_args()
missing=set(required)-old
if args.check:
    for code in sorted(missing):print(code+': '+', '.join(required[code]))
    print(f'{len(required)} current fixed codes checked; {len(missing)} missing')
    sys.exit(bool(missing))
codes=sorted(old|set(required))
header.write_text('#pragma once\n#include <array>\n#include <string_view>\nnamespace startup_conflict129 {\ninline constexpr std::array<std::string_view,'+str(len(codes))+'> KnownStartupErrors129{{\n'+''.join(' "'+code+'",\n' for code in codes)+'}};\n}\n')
print(f'Preserved {len(old)} existing codes and added {len(missing)} current fixed codes')
