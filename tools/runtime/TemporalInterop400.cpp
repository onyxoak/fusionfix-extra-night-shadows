// Separate opt-in diagnostic host; production embeds the same guarded implementation.
#include "../../source/FusionTemporalRuntime400.inc"
BOOL WINAPI DllMain(HMODULE module,DWORD reason,LPVOID){if(reason==DLL_PROCESS_ATTACH){temporal_interop400::self=module;HANDLE thread=CreateThread(nullptr,0,temporal_interop400::Run,nullptr,0,nullptr);if(thread)CloseHandle(thread);}return TRUE;}
