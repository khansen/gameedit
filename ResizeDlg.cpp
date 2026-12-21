//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "ResizeDlg.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TResizeDialog *ResizeDialog;
//---------------------------------------------------------------------------
__fastcall TResizeDialog::TResizeDialog(TComponent* Owner)
    : TForm(Owner)
{
}

//---------------------------------------------------------------------------

int __fastcall TResizeDialog::GetMapWidth(void) {
    return StrToInt(WidthEdit->Text);
}

//---------------------------------------------------------------------------

int __fastcall TResizeDialog::GetMapHeight(void) {
    return StrToInt(HeightEdit->Text);
}

//---------------------------------------------------------------------------

void __fastcall TResizeDialog::OKButtonClick(TObject *Sender)
{
    ModalResult = mrOk;
}
//---------------------------------------------------------------------------
void __fastcall TResizeDialog::CancelButtonClick(TObject *Sender)
{
    ModalResult = mrCancel;
}
//---------------------------------------------------------------------------
