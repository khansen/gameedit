//---------------------------------------------------------------------------
#ifndef macroeditH
#define macroeditH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <Menus.hpp>
//---------------------------------------------------------------------------
class TMacroEditForm : public TForm
{
__published:	// IDE-managed Components
    TScrollBar *ScrollBar;
    TLabel *CHRLabel;
    TLabel *MacroLabel;
    TPopupMenu *PopupMenu;
    TMenuItem *Palette1;
    TMenuItem *N01;
    TMenuItem *N11;
    TMenuItem *N21;
    TMenuItem *N31;
    TMenuItem *Walkability1;
    TMenuItem *Walkthrough1;
    TMenuItem *Solid1;
    TMenuItem *Solidontop1;
    TMenuItem *Ladder1;
    TMenuItem *Door1;
    TMenuItem *N45angle1;
    TMenuItem *N135angle1;
    TMenuItem *N30anglelowerhalf1;
    TMenuItem *N150anglelowerhalf1;
    TMenuItem *N30angleupperhalf1;
    TMenuItem *N150angleupperhalf1;
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormPaint(TObject *Sender);
    
    void __fastcall CHRLabelMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall ScrollBarChange(TObject *Sender);
    void __fastcall MacroLabelMouseDown(TObject *Sender,
          TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall MacroLabelMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall MacroLabelMouseMove(TObject *Sender, TShiftState Shift,
          int X, int Y);
    void __fastcall FormHide(TObject *Sender);
    void __fastcall N31Click(TObject *Sender);
    void __fastcall Solidontop1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TMacroEditForm(TComponent* Owner);
    BYTE CurrentMacro, CurrentTile;
    Bitmap256 MacroBmp, CHRBmp;
    bool isDrawing;
    int Sector;
};
//---------------------------------------------------------------------------
extern PACKAGE TMacroEditForm *MacroEditForm;
//---------------------------------------------------------------------------
#endif
