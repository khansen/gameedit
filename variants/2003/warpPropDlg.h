//---------------------------------------------------------------------------
#ifndef warpPropDlgH
#define warpPropDlgH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Buttons.hpp>
//---------------------------------------------------------------------------
class TWarpPropertiesDialog : public TForm
{
__published:	// IDE-managed Components
    TBitBtn *OKButton;
    TBitBtn *CancelButton;
    TComboBox *AreaComboBox;
    TLabel *AreaLabel;
    TLabel *SectionLabel;
    TEdit *SectionEdit;
    TEdit *WarpEdit;
    TLabel *WarpLabel;
    void __fastcall OKButtonClick(TObject *Sender);
    void __fastcall CancelButtonClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TWarpPropertiesDialog(TComponent* Owner);
    void __fastcall SetByte1(BYTE b2);
    void __fastcall SetByte2(BYTE b2);
    BYTE __fastcall GetByte1(void);
    BYTE __fastcall GetByte2(void);
};
//---------------------------------------------------------------------------
extern PACKAGE TWarpPropertiesDialog *WarpPropertiesDialog;
//---------------------------------------------------------------------------
#endif
