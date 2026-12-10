#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d9.h>
#include <cstdio>
#include <cstdint>
#include <vector>
#include <string>
#include <cstring>

// Owned hidden64x64 device; no game handles, input, Draw or Present.
static std::string Json(const wchar_t*s){
 char u[32768]{};if(!WideCharToMultiByte(CP_UTF8,0,s,-1,u,sizeof u,nullptr,nullptr))return "\"<conversion-failed>\"";
 std::string j="\"";for(const char*p=u;*p;++p){if(*p=='\\'||*p=='\"')j+='\\';j+=*p;}j+='\"';return j;
}
static std::wstring ModulePath(HMODULE m){wchar_t p[32768]{};const auto n=GetModuleFileNameW(m,p,32768);return n&&n<32768?std::wstring(p,n):L"";}
int wmain(int argc,wchar_t**argv){
 if(argc!=4)return 2;
 SetPriorityClass(GetCurrentProcess(),BELOW_NORMAL_PRIORITY_CLASS);
 SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
 if(!SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32|LOAD_LIBRARY_SEARCH_APPLICATION_DIR))return 3;
 FILE*input{};if(_wfopen_s(&input,argv[1],L"rb")||!input)return 4;
 if(fseek(input,0,SEEK_END)){fclose(input);return 5;}const long length=ftell(input);
 if(length<8||length>65536||length%4){fclose(input);return 6;}
 rewind(input);std::vector<DWORD>code(static_cast<size_t>(length)/4);
 const auto bytes=fread(code.data(),1,static_cast<size_t>(length),input);fclose(input);
 if(bytes!=static_cast<size_t>(length)||code.front()!=0xffff0300||code.back()!=0xffff)return 7;
 // Preload the exact game DXVK by absolute path. Proxy's bare vulkan.dll load
 // then resolves this owned-process module, not a different search-path DLL.
 HMODULE dxvk=LoadLibraryExW(argv[3],nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
 if(!dxvk){printf("{\"dxvk_load_error\":%lu}\n",GetLastError());return 8;}
 HMODULE proxy=LoadLibraryExW(argv[2],nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
 if(!proxy){printf("{\"proxy_load_error\":%lu}\n",GetLastError());FreeLibrary(dxvk);return 9;}
 const auto loadedProxy=ModulePath(proxy),loadedDxvk=ModulePath(dxvk);
 const auto create=reinterpret_cast<IDirect3D9*(WINAPI*)(UINT)>(GetProcAddress(proxy,"Direct3DCreate9"));
 if(!create){FreeLibrary(proxy);FreeLibrary(dxvk);return 10;}
 IDirect3D9*api=create(D3D_SDK_VERSION);
 if(!api){FreeLibrary(proxy);FreeLibrary(dxvk);return 11;}
 WNDCLASSW cls{};cls.lpfnWndProc=DefWindowProcW;cls.hInstance=GetModuleHandleW(nullptr);cls.lpszClassName=L"OwnedDXVKShaderAccept388";
 if(!RegisterClassW(&cls)){api->Release();FreeLibrary(proxy);FreeLibrary(dxvk);return 12;}
 HWND window=CreateWindowExW(0,cls.lpszClassName,L"",WS_POPUP,0,0,64,64,nullptr,nullptr,cls.hInstance,nullptr);
 if(!window){UnregisterClassW(cls.lpszClassName,cls.hInstance);api->Release();FreeLibrary(proxy);FreeLibrary(dxvk);return 13;}
 D3DPRESENT_PARAMETERS pp{};pp.Windowed=TRUE;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.hDeviceWindow=window;
 pp.BackBufferWidth=64;pp.BackBufferHeight=64;pp.BackBufferFormat=D3DFMT_UNKNOWN;pp.PresentationInterval=D3DPRESENT_INTERVAL_IMMEDIATE;
 IDirect3DDevice9*device{};const HRESULT deviceResult=api->CreateDevice(0,D3DDEVTYPE_HAL,window,
  D3DCREATE_SOFTWARE_VERTEXPROCESSING|D3DCREATE_FPU_PRESERVE|D3DCREATE_NOWINDOWCHANGES,&pp,&device);
 HRESULT capsResult=E_FAIL,shaderResult=E_FAIL,mutantResult=E_FAIL,roundtripResult=E_FAIL;D3DCAPS9 caps{};
 std::wstring implementation;bool roundtrip=false;
 if(SUCCEEDED(deviceResult)&&device){
  const auto vt=*reinterpret_cast<void***>(device);HMODULE methodModule{};
  if(GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(vt[106]),&methodModule))implementation=ModulePath(methodModule);
  capsResult=device->GetDeviceCaps(&caps);IDirect3DPixelShader9*shader{};
  shaderResult=device->CreatePixelShader(code.data(),&shader);
  if(shader){UINT n=0;roundtripResult=shader->GetFunction(nullptr,&n);
   if(SUCCEEDED(roundtripResult)&&n==bytes){std::vector<unsigned char>returned(n);roundtripResult=shader->GetFunction(returned.data(),&n);roundtrip=SUCCEEDED(roundtripResult)&&n==bytes&&std::memcmp(returned.data(),code.data(),bytes)==0;}
   shader->Release();shader=nullptr;
  }
  const DWORD version=code.front();code.front()=0;mutantResult=device->CreatePixelShader(code.data(),&shader);code.front()=version;
  if(shader)shader->Release();device->Release();
 }
 D3DADAPTER_IDENTIFIER9 adapter{};const HRESULT adapterResult=api->GetAdapterIdentifier(0,0,&adapter);
 const bool visible=IsWindowVisible(window)!=FALSE;
 DestroyWindow(window);UnregisterClassW(cls.lpszClassName,cls.hInstance);api->Release();
 const bool exact=_wcsicmp(loadedProxy.c_str(),argv[2])==0&&_wcsicmp(loadedDxvk.c_str(),argv[3])==0&&_wcsicmp(implementation.c_str(),argv[3])==0;
 printf("{\"proxy\":%s,\"dxvk\":%s,\"device_implementation\":%s,\"exact_loaded_modules\":%s,\"device_hresult\":\"%08lX\",\"caps_hresult\":\"%08lX\",\"shader_hresult\":\"%08lX\",\"invalid_version_hresult\":\"%08lX\",\"roundtrip_hresult\":\"%08lX\",\"bytecode_roundtrip_exact\":%s,\"adapter_hresult\":\"%08lX\",\"vendor\":%lu,\"device\":%lu,\"ps_version\":%lu,\"max_ps30_slots\":%lu,\"draws\":0,\"presents\":0,\"window_shown\":%s}\n",
 Json(loadedProxy.c_str()).c_str(),Json(loadedDxvk.c_str()).c_str(),Json(implementation.c_str()).c_str(),exact?"true":"false",
 static_cast<unsigned long>(deviceResult),static_cast<unsigned long>(capsResult),static_cast<unsigned long>(shaderResult),static_cast<unsigned long>(mutantResult),static_cast<unsigned long>(roundtripResult),roundtrip?"true":"false",
 static_cast<unsigned long>(adapterResult),adapter.VendorId,adapter.DeviceId,caps.PixelShaderVersion,caps.MaxPixelShader30InstructionSlots,visible?"true":"false");
 FreeLibrary(proxy);FreeLibrary(dxvk);
 return exact&&SUCCEEDED(deviceResult)&&SUCCEEDED(capsResult)&&SUCCEEDED(shaderResult)&&FAILED(mutantResult)&&roundtrip&&!visible?0:14;
}
