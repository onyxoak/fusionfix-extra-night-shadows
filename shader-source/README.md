# Shader sources for Liberty's Shadows 2.1.0

See ../BUILD.md for the current paired receiver build.
casters contains the exact unchanged material shader inputs shipped with this
version. world-local retains the original local-material source/assembly chain.
vehicle-fallback and scenery-fade retain the source chain for the base receiver;
the current supplemental generator is ../shader/BuildProxy278.py and the final
headlight filtering append step is headlight-filter/BuildReceiver.py.
Keep the complete matched shader set with the ASI.
