"""PlatformIO pre-build: compress the two dashboard responses, retaining plain HTTP fallback."""
from pathlib import Path
import gzip

Import('env')
src = Path(env.subst('$PROJECT_SRC_DIR'))
out = Path(env.subst('$BUILD_DIR')) / 'web'
out.mkdir(parents=True, exist_ok=True)
env.Append(CPPPATH=[str(out)])
parts = ['#pragma once']
for file, tag, name in [('ui.h','HTML','htmlGz'),('studio_ui.h','STUDIO','studioGz')]:
    raw = (src/file).read_text(encoding='utf8').split('R"'+tag+'(',1)[1].split(')'+tag+'"',1)[0]
    data = gzip.compress(raw.encode('utf8'), mtime=0)
    parts.append('static const uint8_t '+name+'[] PROGMEM={')
    parts.extend(','.join(map(str, data[i:i+24]))+',' for i in range(0,len(data),24))
    parts.append('};')
output = out/'web_assets.h'
text = '\n'.join(parts)+'\n'
if not output.exists() or output.read_text()!=text:
    output.write_text(text)
