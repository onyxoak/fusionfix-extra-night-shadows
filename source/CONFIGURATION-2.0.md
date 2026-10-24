# Configuration

Settings are stored in `plugins/OnyxOak.ExtraNightShadows.ini` beside the ASI.
Choose a preset through the game's Graphics menu or edit the INI after closing
GTA IV. Restart after editing the INI.

The file groups settings by lighting feature and explains each option. High is
the included preset. Lower presets reduce the lighting feature set and cost.
Back up a customized INI before replacing it with a new package's defaults.

The vehicle shadow-box fallback is controlled by the VEHICLE_BOX_SHADOWS
section. Set Enabled to 0 or 1 to disable or enable it, then restart.

For troubleshooting fresh-copy behavior, SUPPORT / ContainedReads236=0 uses
the legacy mapping-query path. Lighting remains enabled.

ReceiverCasterCulling=1 under [SUPPORT] enables the conservative receiver/light-hull test after native hook and bounds checks succeed. Default0; restart required. Set0 to disable it. Lighting and vehicle fallback have separate settings. Offscreen/reflection coverage is still being tested.
