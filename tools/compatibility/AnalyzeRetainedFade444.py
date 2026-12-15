"""Measure retained-cache fade cycles in an authenticated sampled runtime trace.

This evaluates published CPU fades, not the pixels presented by the GPU. Keys
are resolved separately in each process from positively observed positions.
"""
from pathlib import Path
import argparse
import collections
import json


def analyze(events, position, native_only=False):
    counts = collections.Counter()
    for event in events:
        counts.update({light['key'] for light in event['bank']
                       if light['key'] and
                       (not native_only or light['domain'] == 'native-or-other') and
                       sum((a-b)**2 for a, b in zip(light['position'], position)) < .1})
    if not counts:
        raise ValueError('No positively observed source at the requested position')
    key, sightings = counts.most_common(1)[0]
    present = above_half = fully_visible = crossings = 0
    previous = None
    residuals = []
    for event in events:
        entry = next((c for c in event['cache'] if c['key'] == key), None)
        if entry is None:
            previous = None
            continue
        present += 1
        above_half += entry['fade'] > .5
        fully_visible += entry['fade'] <= .01
        if previous and previous['index'] == entry['index'] and previous['fade'] <= .05 < entry['fade']:
            crossings += 1
            priority = next((p for p in event.get('priorities', []) if p['key'] == key), None)
            residuals.append(dict(seconds=event['seconds'], image=event['image'],
                                  frame=event['frame'], cache=entry['index'], fade=entry['fade'],
                                  priority_frame=event.get('priority_frame'),
                                  priority=priority, waiting=event.get('waiting_cache')))
        previous = entry
    return dict(key=key, positively_observed_samples=sightings, samples=len(events),
                seconds=events[-1]['seconds'], resident_samples=present,
                fade_above_half_samples=above_half, fully_visible_samples=fully_visible,
                retained_index_upward_crossings=crossings, residuals=residuals,
                visual_pass=False, not_every_game_frame=True, not_fps_measurement=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('trace', type=Path)
    parser.add_argument('--position', type=float, nargs=3, required=True)
    parser.add_argument('--native-only', action='store_true')
    args = parser.parse_args()
    result = analyze(json.loads((args.trace/'events.json').read_text()), args.position, args.native_only)
    (args.trace/'retained-fade444.json').write_text(json.dumps(result, indent=2)+'\n')
    print(json.dumps(result))
