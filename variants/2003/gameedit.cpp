//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "bmp256.h"
#include "gameedit.h"
#include "areaedit.h"
#include "macroedit.h"
#include "paledit.h"
#include "createarea.h"
#include "ResizeDlg.h"
#include "warpPropDlg.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TMainForm *MainForm;
//---------------------------------------------------------------------------
__fastcall TMainForm::TMainForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::AreaEditor1Click(TObject *Sender)
{
    AreaEditor1->Checked = !AreaEditor1->Checked;
    AreaEditForm->Visible = AreaEditor1->Checked;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MacroEditor1Click(TObject *Sender)
{
    MacroEditor1->Checked = !MacroEditor1->Checked;
    MacroEditForm->Visible = MacroEditor1->Checked;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::PaletteEditor1Click(TObject *Sender)
{
    PaletteEditor1->Checked = !PaletteEditor1->Checked;
    PalEditForm->Visible = PaletteEditor1->Checked;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Exit1Click(TObject *Sender)
{
    Close();
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormCreate(TObject *Sender)
{
// Create bit patterns
    for (int z=0; z<8; z++)
        for (int y=0; y<256; y++)
            for (int x=0; x<8; x++)
                ((BYTE *)BitPatterns[z])[(y << 3) + x] = (BYTE)(((y >> (x ^ 7)) & 1) << z);
// Init sum variables
    AreaLoaded = false;
    AreaModified = false;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadArea1Click(TObject *Sender)
{
    if (AreaLoaded && AreaModified) {
        int result = Application->MessageBox("Current area has been modified. Save changes?", "NES Game Editor", MB_YESNOCANCEL);
        if (result == IDCANCEL)
            return;
        else if (result == IDYES) {
            // save changes
            SaveArea(AreaFileName);
        }
    }
    if (OpenDialog->Execute()) {
        // clear existing data
        ZeroMemory(AreaCHR, 16*256);
        ZeroMemory(AreaObjects, 33*128);
        ZeroMemory(AreaPalette, 32);
        ZeroMemory(AreaMacros, 16*128);
        ZeroMemory(AreaMacroAttribs, 128);
        FillMemory(AreaMacroWalkabilities, 4*128, 8);
        // attempt to read area from file
        int fhnd = FileOpen(OpenDialog->FileName, fmOpenRead);
        int len=0;
        // read graphics+background data
        FileRead(fhnd, AreaCHR, 16*256);
        FileRead(fhnd, AreaPalette, 16);
        FileRead(fhnd, &AreaWidth, 1);
        FileRead(fhnd, &AreaHeight, 1);
        FileRead(fhnd, AreaRooms, AreaWidth*AreaHeight*64);
        FileRead(fhnd, &len, 1);    // # of macros
        FileRead(fhnd, AreaMacros, len*16);
        FileRead(fhnd, AreaMacroAttribs, len);
        FileRead(fhnd, AreaMacroWalkabilities, len*4);
        // read objects
        for (int i=0; i<AreaWidth*AreaHeight; i++) {
            int k = i*33;   // start of object data for room i
            BYTE n;
            FileRead(fhnd, &n, 1);    // # of objects in room i
            AreaObjects[k++] = n;
            // read all objects for this room
            for (int j=0; j<n; j++) {
                BYTE ot, op; // type, position
                FileRead(fhnd, &ot, 1);
                FileRead(fhnd, &op, 1);
                AreaObjects[k+0] = ot;
                AreaObjects[k+1] = op;
                if (ot == 2 || ot == 3) {
                    // read warp data
                    BYTE b1, b2;
                    FileRead(fhnd, &b1, 1);
                    FileRead(fhnd, &b2, 1);
                    AreaObjects[k+2] = b1;
                    AreaObjects[k+3] = b2;
                }
                k += 4;
            }
        }
        FileClose(fhnd);
        //
        AreaFileName = OpenDialog->FileName;
        AreaLoaded = true;
        AreaModified = false;
        AreaEditForm->AreaScrollBarX->Max = (AreaWidth<<3)-8;
        AreaEditForm->AreaScrollBarY->Max = (AreaHeight<<3)-8;
        if (!AreaEditForm->Visible)
            AreaEditForm->Visible = true;
        else
            AreaEditForm->FormShow(Sender);
        if (MacroEditForm->Visible)
            MacroEditForm->FormShow(Sender);
        if (PalEditForm->Visible)
            PalEditForm->FormShow(Sender);
        AreaEditor1->Checked = true;
        View1->Visible = true;
        Caption = "NES Game Editor [" + ExtractFileName(AreaFileName) + "]";
        AreaEditForm->Init();
        PalEditForm->Repaint();
        MacroEditForm->Repaint();
    }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewArea1Click(TObject *Sender)
{
    if (AreaLoaded && AreaModified) {
        int result = Application->MessageBox("Current area has been modified. Save changes?", "NES Game Editor", MB_YESNOCANCEL);
        if (result == IDCANCEL)
            return;
        else if (result == IDYES) {
            // save changes
            SaveArea(AreaFileName);
        }
    }
    if (NewAreaForm->ShowModal() == mrOk) {
        if (AreaLoaded && AreaModified) {
            int result = Application->MessageBox("Current area has been modified. Save changes?", "NES Game Editor", MB_YESNOCANCEL);
            if (result == IDCANCEL)
                return;
            else if (result == IDYES) {
                // save changes
                SaveArea(AreaFileName);
            }
        }
        // clear existing data
        ZeroMemory(AreaCHR, 16*256);
        ZeroMemory(AreaObjects, 33*128);
        ZeroMemory(AreaMacros, 16*128);
        ZeroMemory(AreaMacroAttribs, 128);
        FillMemory(AreaMacroWalkabilities, 4*128, 8);
        // create new area
        AreaWidth = (BYTE)StrToInt(NewAreaForm->WidthEdit->Text);
        AreaHeight = (BYTE)StrToInt(NewAreaForm->HeightEdit->Text);
        CHRFileName = NewAreaForm->CHRFileEdit->Text;
        PalFileName = NewAreaForm->PalFileEdit->Text;
        if (!LoadAreaData())
            return;
        AreaFileName = "";
        AreaLoaded = true;
        AreaModified = false;
        AreaEditForm->AreaScrollBarX->Max = (AreaWidth<<3)-8;
        AreaEditForm->AreaScrollBarY->Max = (AreaHeight<<3)-8;
        if (!AreaEditForm->Visible)
            AreaEditForm->Visible = true;
        else
            AreaEditForm->FormShow(Sender);
        if (MacroEditForm->Visible)
            MacroEditForm->FormShow(Sender);
        if (PalEditForm->Visible)
            PalEditForm->FormShow(Sender);
        View1->Visible = true;
        AreaEditor1->Checked = true;
        AreaEditForm->Init();
    }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormClose(TObject *Sender, TCloseAction &Action)
{
    if (AreaLoaded && AreaModified) {
        int result = Application->MessageBox("Current area has been modified. Save changes?", "NES Game Editor", MB_YESNOCANCEL);
        if (result == IDCANCEL)
            Action = caNone;
        else if (result == IDYES) {
            // save changes
            SaveArea(AreaFileName);
            Action = caFree;
        }
        else
            Action = caFree;
    }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SaveArea1Click(TObject *Sender)
{
    if (AreaFileName == "") {
        SaveAreaAs1Click(Sender);
        return;
    }
    SaveArea(AreaFileName);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SaveAreaAs1Click(TObject *Sender)
{
    if (SaveDialog->Execute()) {
        SaveArea(SaveDialog->FileName);
        Caption = "NES Game Editor [" + ExtractFileName(AreaFileName) + "]";
    }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::SaveArea(AnsiString FileName)
{
    AreaFileName = FileName;
    // write .NGA file
    int fhnd = FileCreate(AreaFileName);
    FileWrite(fhnd, AreaCHR, 16*256);
    FileWrite(fhnd, AreaPalette, 16);
    FileWrite(fhnd, &AreaWidth, 1);
    FileWrite(fhnd, &AreaHeight, 1);
    FileWrite(fhnd, AreaRooms, AreaWidth*AreaHeight*64);
    // figure out number of non-blank macros
    int len;
    for (len=127*16; len>0; len-=16) {
        int sum=0;
        for (int i=0; i<16; i++)
            sum += AreaMacros[len+i];
        if (sum != 0)
            break;
    }
    len >>= 4;  // # of macros
    len++;
    FileWrite(fhnd, &len, 1);
    FileWrite(fhnd, AreaMacros, len*16);
    FileWrite(fhnd, AreaMacroAttribs, len);
    FileWrite(fhnd, AreaMacroWalkabilities, len*4);
    // write object data
    for (int i=0; i<AreaWidth*AreaHeight; i++) {
        int k = i*33;   // start of object data for room i
        int n = AreaObjects[k++];   // # of objects in room i
        FileWrite(fhnd, &n, 1);
        // write all objects for this room
        for (int j=0; j<n; j++) {
            int ot = AreaObjects[k+0];  // object type
            int op = AreaObjects[k+1];  // object position
            FileWrite(fhnd, &ot, 1);
            FileWrite(fhnd, &op, 1);
            if (ot == 2 || ot == 3) {
                // write warp data
                int b1 = AreaObjects[k+2];
                int b2 = AreaObjects[k+3];
                FileWrite(fhnd, &b1, 1);
                FileWrite(fhnd, &b2, 1);
            }
            k += 4;
        }
    }
    FileClose(fhnd);
    AreaModified = false;
}

//---------------------------------------------------------------------------

void __fastcall TMainForm::File1Click(TObject *Sender)
{
    SaveArea1->Enabled = AreaLoaded && AreaModified;
    SaveAreaAs1->Enabled = AreaLoaded;
    ResizeArea1->Enabled = AreaLoaded;
}
//---------------------------------------------------------------------------

bool __fastcall TMainForm::LoadAreaData(void)
{
    // attempt to load CHR
    int fhnd = FileOpen(CHRFileName, fmOpenRead);
    if (fhnd == -1) {
        Application->MessageBox("Error: Could not open CHR file.", "NES Game Editor", MB_OK | MB_ICONERROR);
        return false;
    }
    FileRead(fhnd, AreaCHR, 16*256);    // attempt to read 256 tiles
    FileClose(fhnd);
    // attempt to load palette
    fhnd = FileOpen(PalFileName, fmOpenRead);
    if (fhnd == -1) {
        Application->MessageBox("Error: Could not open palette file.", "NES Game Editor", MB_OK | MB_ICONERROR);
        return false;
    }
    FileRead(fhnd, AreaPalette, 16);    // attempt to 16 colors
    FileClose(fhnd);
    PalEditForm->Repaint();    // refresh palette window
    return true;
}

//---------------------------------------------------------------------------

void __fastcall TMainForm::N441Click(TObject *Sender)
{
    ((TMenuItem *)Sender)->Checked = true;
    AreaEditForm->step = (double)((TMenuItem *)Sender)->Tag/4;
    int smx = (AreaWidth<<3)-(16*AreaEditForm->step);
    if (smx < 0)
        smx = 0;
    if (AreaEditForm->AreaScrollBarX->Position > smx)
        AreaEditForm->AreaScrollBarX->Position = smx;
    AreaEditForm->AreaScrollBarX->Max = smx;
    int smy = (AreaHeight<<3)-(16*AreaEditForm->step);
    if (smy < 0)
        smy = 0;
    if (AreaEditForm->AreaScrollBarY->Position > smy)
        AreaEditForm->AreaScrollBarY->Position = smy;
    AreaEditForm->AreaScrollBarY->Max = smy;
    AreaEditForm->RenderScreen();
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::InsertObject1Click(TObject *Sender)
{
    AreaEditForm->InsertObject();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::DeleteObject1Click(TObject *Sender)
{
    AreaEditForm->DeleteSelectedObject();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ResizeArea1Click(TObject *Sender)
{
    ResizeDialog->WidthEdit->Text = AreaWidth;
    ResizeDialog->HeightEdit->Text = AreaHeight;
    if (ResizeDialog->ShowModal() == mrOk) {
        int NewAreaWidth = ResizeDialog->GetMapWidth();
        int NewAreaHeight = ResizeDialog->GetMapHeight();
        BYTE NewAreaRooms[64*128];
        BYTE NewAreaObjects[33*128];
        ZeroMemory(NewAreaRooms, 64*128);
        for (int y=0; y<NewAreaHeight; y++) {
            if (y >= AreaHeight)
                continue;
            for (int x=0; x<NewAreaWidth; x++) {
                if (x >= AreaWidth)
                    continue;
                CopyMemory(&NewAreaRooms[x*64+(y*NewAreaWidth*64)], &AreaRooms[x*64+(y*AreaWidth*64)], 64);
                CopyMemory(&NewAreaObjects[x*33+(y*NewAreaWidth*33)], &AreaObjects[x*33+(y*AreaWidth*33)], 33);
            }
        }
        CopyMemory(AreaRooms, NewAreaRooms, 64*128);
        CopyMemory(AreaObjects, NewAreaObjects, 33*128);
        AreaWidth = (BYTE)NewAreaWidth;
        AreaHeight = (BYTE)NewAreaHeight;
        AreaModified = true;
        AreaEditForm->AreaScrollBarX->Max = (AreaWidth<<3)-8;
        AreaEditForm->AreaScrollBarY->Max = (AreaHeight<<3)-8;
        AreaEditForm->RenderScreen();
    }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::EditObjPropsClick(TObject *Sender)
{
    AreaEditForm->EditObjectProperties();
}
//---------------------------------------------------------------------------

