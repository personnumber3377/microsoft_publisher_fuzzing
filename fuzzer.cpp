
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <iostream>

typedef HRESULT (__stdcall *HrGetInboundConverter_t)(void** out);
typedef HRESULT (__stdcall *HrInitFileConverterDll_t)(void**);

struct ConverterVtable {
    void* initialize;
    void* set_flag;
    void* free_fn;
    HRESULT (__fastcall *maybe_parse)(void* self, const wchar_t* in, const wchar_t* out);
    void* ret_const;
    void* set_attr;
};

int wmain(int argc, wchar_t** argv) {

    // :D

    SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);

    AddDllDirectory(L"C:\\Program Files\\Microsoft Office\\root\\Office16");
    AddDllDirectory(L"C:\\Program Files\\Common Files\\Microsoft Shared\\OFFICE16");

    AddDllDirectory(L"C:\\Program Files\\Microsoft Office\\root\\vfs\\ProgramFilesCommonX64\\Microsoft Shared\\OFFICE16");

    AddDllDirectory(L"C:\\Program Files\\Microsoft Office\\root\\vfs\\ProgramFilesCommonX86\\Microsoft Shared\\OFFICE16");

    HMODULE h = LoadLibraryW(L"pubconv.dll");
    if (!h) {
        printf("Failed loading pubconv.dll file...\n");
        DWORD err = GetLastError();

        LPWSTR msg = nullptr;
        FormatMessageW(
            FORMAT_MESSAGE_ALLOCATE_BUFFER |
            FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
            NULL,
            err,
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            (LPWSTR)&msg,
            0,
            NULL
        );

        std::wcout << L"LoadLibrary failed with error " << err << L": "
                   << (msg ? msg : L"(no message)") << std::endl;

        if (msg) LocalFree(msg);
        return 0;
    }

    auto init = (HrInitFileConverterDll_t)GetProcAddress(h, "HrInitFileConverterDll");
    printf("Calling init...\n");
    void* fake = nullptr; // this is WRONG but test anyway
    init(&fake);
    printf("After calling init...\n");



    auto get_conv = (HrGetInboundConverter_t)GetProcAddress(h, "HrGetInboundConverter");
    if (!get_conv) {
        printf("Failed to get the converter function from the DLL...\n");
        return 0;
    }

    void* obj = nullptr;
    HRESULT hr = get_conv(&obj);
    if (FAILED(hr) || !obj) {
        // Printf
        printf("Failed to get converter...\n");
        return 0;
    }

    auto vtbl = *(ConverterVtable**)obj;

    const wchar_t* in  = argv[1];
    const wchar_t* out = L"C:\\temp\\out.tmp";

    __try {
        vtbl->maybe_parse(obj, in, out);
        // Called maybe parse...
        printf("Called...\n");
    } __except(EXCEPTION_EXECUTE_HANDLER) {
    }

    return 0;
}