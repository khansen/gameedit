//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "bmp256.h"
#include "createarea.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TNewAreaForm *NewAreaForm;
//---------------------------------------------------------------------------
__fastcall TNewAreaForm::TNewAreaForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TNewAreaForm::OKButtonClick(TObject *Sender)
{
    char buf[256];
    int aw = StrToInt(WidthEdit->Text);
    int ah = StrToInt(HeightEdit->Text);
    if (aw*ah > 128) {
        Application->MessageBox("Width*Height > 128.", "NES Game Editor", MB_OK | MB_ICONERROR);
            return;
        }
    else if (aw==0 || ah==0) {
        Application->MessageBox("Width and Height must both be non-zero.", "NES Game Editor", MB_OK | MB_ICONERROR);
        return;
    }
    if (CHRFileEdit->Text.Length()==0) {
        Application->MessageBox("Please specify a valid CHR file.", "NES Game Editor", MB_OK | MB_ICONERROR);
        return;
    }
    if (PalFileEdit->Text.Length()==0) {
        Application->MessageBox("Please specify a valid palette file.", "NES Game Editor", MB_OK | MB_ICONERROR);
        return;
    }
    if (!FileExists(CHRFileEdit->Text)) {
        wsprintf(buf, "The file '%s' does not exist.", CHRFileEdit->Text.c_str());
        Application->MessageBox(buf, "NES Game Editor", MB_OK | MB_ICONERROR);
        return;
    }
    if (!FileExists(PalFileEdit->Text)) {
        wsprintf(buf, "The file '%s' does not exist.", PalFileEdit->Text.c_str());
        Application->MessageBox(buf, "NES Game Editor", MB_OK | MB_ICONERROR);
        return;
    }
    ModalResult = mrOk;
}
//---------------------------------------------------------------------------
void __fastcall TNewAreaForm::CancelButtonClick(TObject *Sender)
{
    ModalResult = mrCancel;
}
//---------------------------------------------------------------------------
void __fastcall TNewAreaForm::Button1Click(TObject *Sender)
{
    if (OpenDialog->Execute()) {
        CHRFileEdit->Text = OpenDialog->FileName;
    }
}
//---------------------------------------------------------------------------
void __fastcall TNewAreaForm::Button2Click(TObject *Sender)
{
    if (OpenDialog->Execute()) {
        PalFileEdit->Text = OpenDialog->FileName;
    }
}
//---------------------------------------------------------------------------
