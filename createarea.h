//---------------------------------------------------------------------------
#ifndef createareaH
#define createareaH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Mask.hpp>
#include <ExtCtrls.hpp>
#include <Dialogs.hpp>
//---------------------------------------------------------------------------
class TNewAreaForm : public TForm
{
__published:	// IDE-managed Components
    TButton *OKButton;
    TButton *CancelButton;
    TEdit *CHRFileEdit;
    TLabel *Label1;
    TButton *Button1;
    TEdit *PalFileEdit;
    TLabel *Label2;
    TButton *Button2;
    TLabel *Label3;
    TMaskEdit *WidthEdit;
    TLabel *Label4;
    TMaskEdit *HeightEdit;
    TBevel *Bevel1;
    TOpenDialog *OpenDialog;
    void __fastcall OKButtonClick(TObject *Sender);
    void __fastcall CancelButtonClick(TObject *Sender);
    void __fastcall Button1Click(TObject *Sender);
    void __fastcall Button2Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TNewAreaForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TNewAreaForm *NewAreaForm;
//---------------------------------------------------------------------------
#endif
