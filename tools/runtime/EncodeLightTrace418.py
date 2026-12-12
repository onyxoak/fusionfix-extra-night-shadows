"""Export sampled diagnostic JPEG sequences with their measured VFR timing.

This encodes existing evidence only. It cannot turn sampled pictures into a
recording of every game frame. Keep the original events and images for analysis.
"""
from pathlib import Path
import argparse
import json
import re
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--trace', type=Path, required=True)
    parser.add_argument('--ffmpeg', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    root = args.trace.resolve(strict=True)
    output = args.output.resolve()
    timeline = output.with_suffix('.ffconcat')
    if output.exists() or timeline.exists():
        raise ValueError('Preserve existing evidence exports')
    events = json.loads((root / 'events.json').read_text(encoding='utf-8'))
    if len(events) < 2:
        raise ValueError('Consecutive sampled images required')
    lines = ['ffconcat version 1.0']
    for index, event in enumerate(events):
        if not re.fullmatch(r'frame-\d+\.jpg', event['image']):
            raise ValueError('Unexpected capture image name')
        image = (root / event['image']).resolve(strict=True)
        if not image.is_relative_to(root):
            raise ValueError('Image escaped the captured evidence directory')
        name = image.as_posix()
        if '\n' in name or '\r' in name:
            raise ValueError('Invalid concat path')
        name = name.replace("'", "'\\''")
        duration = (events[index+1]['seconds'] - event['seconds'] if index+1 < len(events)
                    else event['seconds'] - events[index-1]['seconds'])
        if not 0 < duration < 2:
            raise ValueError('Missing/disordered capture timing')
        lines.extend(["file '" + name + "'", 'duration ' + str(duration)])
    lines.append("file '" + name + "'")
    output.parent.mkdir(parents=True, exist_ok=True)
    timeline.write_text('\n'.join(lines) + '\n', encoding='utf-8')
    subprocess.run([str(args.ffmpeg.resolve(strict=True)), '-nostdin', '-n', '-loglevel', 'warning',
        '-protocol_whitelist', 'file,pipe', '-f', 'concat', '-safe', '0', '-i', str(timeline),
        '-fps_mode', 'vfr', '-vf', 'scale=1280:-2', '-c:v', 'libx264', '-preset', 'fast',
        '-crf', '22', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', str(output)], check=True)
    print(json.dumps(dict(output=str(output),samples=len(events),not_every_game_frame=True)))


if __name__ == '__main__':
    main()
