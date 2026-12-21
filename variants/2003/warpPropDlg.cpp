//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "warpPropDlg.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TWarpPropertiesDialog *WarpPropertiesDialog;
//---------------------------------------------------------------------------
__fastcall TWarpPropertiesDialog::TWarpPropertiesDialog(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TWarpPropertiesDialog::OKButtonClick(TObject *Sender)
{
    ModalResult = mrOk;
}
//---------------------------------------------------------------------------
void __fastcall TWarpPropertiesDialog::CancelButtonClick(TObject *Sender)
{
    ModalResult = mrCancel;
}
//---------------------------------------------------------------------------

BYTE __fastcall TWarpPropertiesDialog::GetByte1(void) {
    return (BYTE)((AreaComboBox->ItemIndex << 5)|(StrToInt("0x"+SectionEdit->Text)));
}

//---------------------------------------------------------------------------

BYTE __fastcall TWarpPropertiesDialog::GetByte2(void) {
    return (BYTE)StrToInt("0x"+WarpEdit->Text);
}
//---------------------------------------------------------------------------

void __fastcall TWarpPropertiesDialog::SetByte1(BYTE b1) {
    AreaComboBox->ItemIndex = b1 >> 5;
    SectionEdit->Text = IntToHex(b1 & 0x1F, 2);
}

//---------------------------------------------------------------------------

void __fastcall TWarpPropertiesDialog::SetByte2(BYTE b2) {
    WarpEdit->Text = IntToHex(b2, 2);
}
