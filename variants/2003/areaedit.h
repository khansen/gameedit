//---------------------------------------------------------------------------
#ifndef areaeditH
#define areaeditH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ComCtrls.hpp>
//---------------------------------------------------------------------------
class TAreaEditForm : public TForm
{
__published:	// IDE-managed Components
    TLabel *AreaLabel;
    TLabel *SelectLabel;
    TScrollBar *ScrollBar;
    TLabel *MacroLabel;
    TScrollBar *AreaScrollBarX;
    TScrollBar *AreaScrollBarY;
    TStatusBar *AreaStatusBar;
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall FormPaint(TObject *Sender);
    void __fastcall FormKeyDown(TObject *Sender, WORD &Key,
          TShiftState Shift);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall AreaLabelMouseDown(TObject *Sender,
          TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall AreaLabelMouseMove(TObject *Sender, TShiftState Shift,
          int X, int Y);
    void __fastcall AreaLabelMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall SelectLabelMouseDown(TObject *Sender,
          TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall ScrollBarChange(TObject *Sender);
    void __fastcall AreaScrollBarYChange(TObject *Sender);
    void __fastcall AreaScrollBarXChange(TObject *Sender);
    void __fastcall FormHide(TObject *Sender);
private:	// User declarations
public:		// User declarations
    void __fastcall EditObjectProperties(void);
    void __fastcall RenderScreen(void);
    void __fastcall DrawSelection(void);
    void __fastcall DrawMacro(BYTE MacroNum, Bitmap256 *bmp, int x, int y, double step);
    void __fastcall InsertObject(void);
    void __fastcall DeleteSelectedObject(void);
    void __fastcall Init(void);
    Bitmap256 AreaBmp, SelectBmp, MacroBmp;
    BYTE MapOfsX, MapOfsY;
    BYTE RoomOfsX, RoomOfsY;
    BYTE CurrentMacro;
    bool isDrawing;
    bool isMovingObject;
    double step;
    BYTE *selobjdata;
    int selobjindex;
    __fastcall TAreaEditForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TAreaEditForm *AreaEditForm;
//---------------------------------------------------------------------------
#endif
