#include <cassert>
#include <cstdio>
#include <string>

#define __fastcall
using BYTE = unsigned char;
struct TMainForm {
    int AreaWidth = 2, AreaHeight = 2;
    BYTE AreaObjects[33 * 128]{};
    bool AreaModified = false;
} form;
TMainForm *MainForm = &form;

struct TAreaEditForm {
    BYTE RoomOfsX = 0, RoomOfsY = 0, MapOfsX = 0, MapOfsY = 0;
    BYTE *selobjdata = nullptr;
    int selobjindex = 0, renders = 0;
    void RenderScreen() { ++renders; }
    void InsertObject();
    void DeleteSelectedObject();
};

struct TWarpPropertiesDialog {
    struct Combo { int ItemIndex; } area;
    Combo *AreaComboBox = &area;
    struct Edit { std::string Text; } section, warp;
    Edit *SectionEdit = &section, *WarpEdit = &warp;
    BYTE GetByte1();
    BYTE GetByte2();
    void SetByte1(BYTE);
    void SetByte2(BYTE);
};
int StrToInt(const std::string &s) { return std::stoi(s, nullptr, 0); }
std::string IntToHex(int n, int width) {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%0*X", width, n);
    return buf;
}

#include "../build/methods.inc"

int main() {
    TAreaEditForm editor;
    BYTE *objects = form.AreaObjects;
    editor.InsertObject();
    assert(objects[0] == 1 && objects[1] == 0 && objects[2] == 0x88);
    assert(form.AreaModified && editor.renders == 1);
    objects[3] = 5;
    objects[4] = 0x19;
    objects[0] = 2;
    editor.selobjdata = objects;
    editor.DeleteSelectedObject();
    assert(objects[0] == 1 && objects[1] == 5 && objects[2] == 0x19);
    assert(!editor.selobjdata && editor.renders == 2);

    // Fill the current room. An extra insertion must leave the next room alone.
    for (int i = 1; i < 16; ++i) editor.InsertObject();
    form.AreaModified = false;
    objects[33] = 3;
    editor.InsertObject();
    assert(objects[0] == 16 && objects[33] == 3 && !form.AreaModified);
    editor.RoomOfsX = 7;
    editor.RoomOfsY = 4;
    editor.InsertObject();
    assert(objects[99] == 1 && objects[101] == 6);
    editor.MapOfsY = 1;
    editor.InsertObject();
    assert(objects[165] == 0);

    TWarpPropertiesDialog dialog{};
    for (int value = 0; value <= 255; ++value) {
        dialog.SetByte1(value);
        dialog.SetByte2(255 - value);
        assert(dialog.area.ItemIndex == value / 32);
        assert(dialog.section.Text == IntToHex(value % 32, 2));
        assert(dialog.GetByte1() == value && dialog.GetByte2() == 255 - value);
    }
}
