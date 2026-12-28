/*
 * ITE 8291 per-key keyboard (048D:600B) in place of the Legion Spectrum one.
 * Modified from LegionDynamicLighting (GPL-3.0), December 2026.
 * Protocol from github.com/EpicYamo/BetterRGB (MIT).
 */
#include "Keyboard.h"

#include <cfgmgr32.h>
#include <hidsdi.h>
#include <wchar.h>

#define ITE_PRODUCT_ID 0x600Bu
#define ITE_USAGE_PAGE 0xFF03u
#define ITE_FRAME_LEN  512u
#define ITE_CHUNK_LEN  64u

typedef struct {
    USHORT offset;  /* position of the key in the 512 byte frame */
    USHORT centre;  /* key centre, in hundredths of a key width */
    UCHAR row;
    UCHAR usage;    /* HID keyboard usage, 0 for none */
} ITE_KEY;

static const ITE_KEY Keys[] = {
    { 21,   50, 0, 0x29},
    { 45,  150, 0, 0x3A},
    { 69,  250, 0, 0x3B},
    { 93,  350, 0, 0x3C},
    {117,  450, 0, 0x3D},
    {141,  550, 0, 0x3E},
    {165,  650, 0, 0x3F},
    {189,  750, 0, 0x40},
    {213,  850, 0, 0x41},
    {237,  950, 0, 0x42},
    {261, 1050, 0, 0x43},
    {285, 1150, 0, 0x44},
    {309, 1250, 0, 0x45},
    {333, 1350, 0, 0x00},
    {357, 1450, 0, 0x46},
    {381, 1550, 0, 0x4C},
    {405, 1650, 0, 0x4A},
    {429, 1750, 0, 0x4B},
    {453, 1850, 0, 0x4E},
    {477, 1950, 0, 0x4D},
    { 17,   50, 1, 0x35},
    { 41,  150, 1, 0x1E},
    { 65,  250, 1, 0x1F},
    { 89,  350, 1, 0x20},
    {113,  450, 1, 0x21},
    {137,  550, 1, 0x22},
    {161,  650, 1, 0x23},
    {185,  750, 1, 0x24},
    {209,  850, 1, 0x25},
    {233,  950, 1, 0x26},
    {257, 1050, 1, 0x27},
    {281, 1150, 1, 0x2D},
    {305, 1250, 1, 0x2E},
    {353, 1400, 1, 0x2A},
    {377, 1550, 1, 0x53},
    {401, 1650, 1, 0x54},
    {425, 1750, 1, 0x55},
    {449, 1850, 1, 0x56},
    { 13,   75, 2, 0x2B},
    { 61,  200, 2, 0x14},
    { 85,  300, 2, 0x1A},
    {109,  400, 2, 0x08},
    {133,  500, 2, 0x15},
    {157,  600, 2, 0x17},
    {181,  700, 2, 0x1C},
    {205,  800, 2, 0x18},
    {229,  900, 2, 0x0C},
    {253, 1000, 2, 0x12},
    {277, 1100, 2, 0x13},
    {301, 1200, 2, 0x2F},
    {325, 1300, 2, 0x30},
    {349, 1425, 2, 0x28},
    {373, 1550, 2, 0x5F},
    {397, 1650, 2, 0x60},
    {421, 1750, 2, 0x61},
    {445, 1850, 2, 0x57},
    {  9,   90, 3, 0x39},
    { 57,  230, 3, 0x04},
    { 81,  330, 3, 0x16},
    {105,  430, 3, 0x07},
    {129,  530, 3, 0x09},
    {153,  630, 3, 0x0A},
    {177,  730, 3, 0x0B},
    {201,  830, 3, 0x0D},
    {225,  930, 3, 0x0E},
    {249, 1030, 3, 0x0F},
    {273, 1130, 3, 0x33},
    {297, 1230, 3, 0x34},
    {321, 1390, 3, 0x32},
    {369, 1550, 3, 0x5C},
    {393, 1650, 3, 0x5D},
    {417, 1750, 3, 0x5E},
    { 29,   65, 4, 0xE1},
    { 53,  180, 4, 0x64},
    { 77,  280, 4, 0x1D},
    {101,  380, 4, 0x1B},
    {125,  480, 4, 0x06},
    {149,  580, 4, 0x19},
    {173,  680, 4, 0x05},
    {197,  780, 4, 0x11},
    {221,  880, 4, 0x10},
    {245,  980, 4, 0x36},
    {269, 1080, 4, 0x37},
    {293, 1180, 4, 0x38},
    {341, 1365, 4, 0xE5},
    {365, 1550, 4, 0x59},
    {389, 1650, 4, 0x5A},
    {413, 1750, 4, 0x5B},
    {437, 1850, 4, 0x58},
    {  1,   65, 5, 0xE0},
    { 49,  180, 5, 0x00},
    { 73,  280, 5, 0xE3},
    { 97,  380, 5, 0xE2},
    {169,  715, 5, 0x2C},
    {241, 1050, 5, 0xE6},
    {289, 1150, 5, 0x00},
    {337, 1250, 5, 0x52},
    {385, 1400, 5, 0x62},
    {409, 1550, 5, 0x63},
    {313, 1150, 6, 0x50},
    {433, 1250, 6, 0x51},
    {361, 1350, 6, 0x4F},
};

#define KEY_COUNT (sizeof(Keys) / sizeof(Keys[0]))

VOID KeyboardInit(_Out_ PKEYBOARD Keyboard)
{
    Keyboard->Handle = INVALID_HANDLE_VALUE;
}

VOID KeyboardClose(_Inout_ PKEYBOARD Keyboard)
{
    if (Keyboard->Handle != INVALID_HANDLE_VALUE) {
        CloseHandle(Keyboard->Handle);
        Keyboard->Handle = INVALID_HANDLE_VALUE;
    }
}

static BOOL IsRgbCollection(_In_ PCWSTR Path)
{
    HANDLE handle;
    HIDD_ATTRIBUTES attributes;
    PHIDP_PREPARSED_DATA preparsed = NULL;
    HIDP_CAPS caps;
    BOOL match = FALSE;

    handle = CreateFileW(Path, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);
    if (handle == INVALID_HANDLE_VALUE) {
        return FALSE;
    }
    attributes.Size = sizeof(attributes);
    if (HidD_GetAttributes(handle, &attributes) && attributes.VendorID == SP_VENDOR_ID &&
        attributes.ProductID == ITE_PRODUCT_ID && HidD_GetPreparsedData(handle, &preparsed)) {
        if (HidP_GetCaps(preparsed, &caps) == HIDP_STATUS_SUCCESS && caps.UsagePage == ITE_USAGE_PAGE) {
            match = TRUE;
        }
        HidD_FreePreparsedData(preparsed);
    }
    CloseHandle(handle);
    return match;
}

/* Exclusive first, so the vendor service cannot overwrite; shared if it is already open. */
static HANDLE OpenPath(_In_ PCWSTR Path)
{
    HANDLE handle = CreateFileW(Path, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);

    if (handle == INVALID_HANDLE_VALUE) {
        handle = CreateFileW(Path, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                             NULL, OPEN_EXISTING, 0, NULL);
    }
    return handle;
}

BOOL KeyboardOpen(_Inout_ PKEYBOARD Keyboard)
{
    GUID hidGuid;
    ULONG length = 0;
    PWSTR list;
    PWSTR path;

    KeyboardClose(Keyboard);
    HidD_GetHidGuid(&hidGuid);
    if (CM_Get_Device_Interface_List_SizeW(&length, &hidGuid, NULL,
                                           CM_GET_DEVICE_INTERFACE_LIST_PRESENT) != CR_SUCCESS || length <= 1) {
        return FALSE;
    }
    list = (PWSTR)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, length * sizeof(WCHAR));
    if (list == NULL) {
        return FALSE;
    }
    if (CM_Get_Device_Interface_ListW(&hidGuid, NULL, list, length,
                                      CM_GET_DEVICE_INTERFACE_LIST_PRESENT) == CR_SUCCESS) {
        for (path = list; *path != L'\0'; path += wcslen(path) + 1) {
            if (IsRgbCollection(path)) {
                Keyboard->Handle = OpenPath(path);
                break;
            }
        }
    }
    HeapFree(GetProcessHeap(), 0, list);
    return Keyboard->Handle != INVALID_HANDLE_VALUE;
}

static BOOL Feature(_In_ PKEYBOARD Keyboard, UCHAR a, UCHAR b, UCHAR c, UCHAR d, UCHAR e)
{
    UCHAR report[9] = { 0 };

    report[1] = a;
    report[2] = b;
    report[3] = c;
    report[4] = d;
    report[5] = e;
    return HidD_SetFeature(Keyboard->Handle, report, sizeof(report));
}

static BOOL Output(_In_ PKEYBOARD Keyboard, _In_reads_opt_(ITE_CHUNK_LEN) const UCHAR *Data)
{
    UCHAR report[ITE_CHUNK_LEN + 1] = { 0 };
    DWORD written = 0;

    if (Data != NULL) {
        CopyMemory(report + 1, Data, ITE_CHUNK_LEN);
    }
    return WriteFile(Keyboard->Handle, report, sizeof(report), &written, NULL);
}

/* The ITE 8291 has no profiles to read or switch. */
BOOL KeyboardGetProfile(_Inout_ PKEYBOARD Keyboard, _Out_ UCHAR *Profile)
{
    UNREFERENCED_PARAMETER(Keyboard);
    *Profile = 1;
    return TRUE;
}

BOOL KeyboardShowProfile(_Inout_ PKEYBOARD Keyboard, _In_ UCHAR Profile)
{
    UNREFERENCED_PARAMETER(Keyboard);
    UNREFERENCED_PARAMETER(Profile);
    return TRUE;
}

BOOL KeyboardAurora(_Inout_ PKEYBOARD Keyboard, _In_ BOOL Start, _In_ UCHAR Profile)
{
    UNREFERENCED_PARAMETER(Profile);
    if (!Start) {
        return TRUE;
    }
    return Feature(Keyboard, 0x12, 0, 0x03, 0, 0) && Output(Keyboard, NULL) &&
           Feature(Keyboard, 0x08, 0x02, 0x33, 0, 0x32);
}

BOOL KeyboardSendFrame(_Inout_ PKEYBOARD Keyboard, _In_ const la_array *Lamps)
{
    UCHAR frame[ITE_FRAME_LEN] = { 0 };
    UINT i;

    for (i = 0; i < Lamps->lamp_count; i++) {
        UINT offset = Lamps->lamps[i].key_code;

        if (offset + 3 <= ITE_FRAME_LEN) {
            frame[offset] = Lamps->frame[i].r;
            frame[offset + 1] = Lamps->frame[i].g;
            frame[offset + 2] = Lamps->frame[i].b;
        }
    }
    if (!Feature(Keyboard, 0x12, 0, 0, 0x08, 0)) {
        return FALSE;
    }
    for (i = 0; i < ITE_FRAME_LEN; i += ITE_CHUNK_LEN) {
        if (!Output(Keyboard, frame + i)) {
            return FALSE;
        }
    }
    return TRUE;
}

VOID KeyboardBuildLamps(_In_ const sp_geometry *Geometry, _Out_ la_array *Lamps)
{
    UINT i;

    ZeroMemory(Lamps, sizeof(*Lamps));
    Lamps->lamp_count = (uint16_t)KEY_COUNT;
    Lamps->width_um = Geometry->width_um;
    Lamps->height_um = Geometry->height_um;
    Lamps->depth_um = Geometry->depth_um;
    Lamps->kind = LA_KIND_KEYBOARD;
    Lamps->min_update_us = Geometry->update_interval_us;

    for (i = 0; i < KEY_COUNT; i++) {
        la_lamp *lamp = &Lamps->lamps[i];

        lamp->x_um = (uint32_t)((uint64_t)Geometry->width_um * Keys[i].centre / 2000u);
        lamp->y_um = Geometry->height_um * (2u * Keys[i].row + 1u) / 14u;
        lamp->latency_us = Geometry->update_interval_us;
        lamp->purposes = LA_PURPOSE_CONTROL;
        lamp->input_binding = Keys[i].usage;
        lamp->key_code = Keys[i].offset;
    }
}
