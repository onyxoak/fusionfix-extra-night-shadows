"""Extract the actual synchronous corona submission for integration testing."""
from pathlib import Path
import hashlib
import sys

source, output = map(Path, sys.argv[1:])
text = source.read_text()
body = text[text.index('void Submit('):text.index('void Disable() noexcept;')]
result = '// Actual CoronaLightRuntime20.inc SHA256 ' + hashlib.sha256(source.read_bytes()).hexdigest() + '\n' + body
if not output.exists() or output.read_text() != result:
    output.write_text(result)
