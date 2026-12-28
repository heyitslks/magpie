// Copyright the magpie contributors.
// SPDX-License-Identifier: Apache-2.0

#define COBJMACROS
#include <windows.h>
#include <shobjidl.h>
#include <stdint.h>
#include <string.h>

/// Shows the folder dialog and writes the path of the picked folder to `out`, without a zero at
/// the end. Returns how many units that took, 0 if the user picked nothing, or a failed HRESULT.
/// `out` holds `cap` units. Must run on the thread that owns the window.
int32_t magpie_pick_folder(uint16_t *out, uint32_t cap) {
    IFileOpenDialog *dialog = NULL;
    IShellItem *item = NULL;
    PWSTR path = NULL;
    DWORD options = 0;
    int32_t units = 0;

    // The window has already done this for its thread, and then it is only counted.
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    HRESULT hr = CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileOpenDialog, (void **)&dialog);
    if (SUCCEEDED(hr)) hr = IFileOpenDialog_GetOptions(dialog, &options);
    if (SUCCEEDED(hr)) hr = IFileOpenDialog_SetOptions(dialog, options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_NOCHANGEDIR);
    if (SUCCEEDED(hr)) hr = IFileOpenDialog_Show(dialog, GetActiveWindow());
    if (SUCCEEDED(hr)) hr = IFileOpenDialog_GetResult(dialog, &item);
    if (SUCCEEDED(hr)) hr = IShellItem_GetDisplayName(item, SIGDN_FILESYSPATH, &path);
    if (SUCCEEDED(hr)) {
        size_t length = wcslen(path);
        if (length > cap) {
            hr = HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER);
        } else {
            memcpy(out, path, length * sizeof *out);
            units = (int32_t)length;
        }
    }

    CoTaskMemFree(path);
    if (item) IShellItem_Release(item);
    if (dialog) IFileOpenDialog_Release(dialog);
    if (SUCCEEDED(com)) CoUninitialize();
    if (hr == HRESULT_FROM_WIN32(ERROR_CANCELLED)) return 0;
    return FAILED(hr) ? hr : units;
}
