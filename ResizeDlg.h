//---------------------------------------------------------------------------
#ifndef ResizeDlgH
#define ResizeDlgH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
//---------------------------------------------------------------------------
class TResizeDialog : public TForm
{
__published:	// IDE-managed Components
    TUpDown *UpDown1;
    TLabel *WidthLabel;
    TEdit *WidthEdit;
    TLabel *HeightLabel;
    TEdit *HeightEdit;
    TUpDown *UpDown2;
    TButton *OKButton;
    TButton *CancelButton;
    void __fastcall OKButtonClick(TObject *Sender);
    void __fastcall CancelButtonClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TResizeDialog(TComponent* Owner);
    int __fastcall GetMapWidth(void);
    int __fastcall GetMapHeight(void);
};
//---------------------------------------------------------------------------
extern PACKAGE TResizeDialog *ResizeDialog;
//---------------------------------------------------------------------------
#endif
