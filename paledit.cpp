//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "bmp256.h"
#include "nespal.h"
#include "paledit.h"
#include "gameedit.h"
#include "areaedit.h"
#include "macroedit.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TPalEditForm *PalEditForm;
//---------------------------------------------------------------------------
__fastcall TPalEditForm::TPalEditForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TPalEditForm::FormCreate(TObject *Sender)
{
TShape *NESColorBoxes[64] = {
Shape17, Shape18, Shape19, Shape20, Shape21, Shape22, Shape23, Shape24,
Shape25, Shape26, Shape27, Shape28, Shape29, Shape30, Shape31, Shape32,
Shape33, Shape34, Shape35, Shape36, Shape37, Shape38, Shape39, Shape40,
Shape41, Shape42, Shape43, Shape44, Shape45, Shape46, Shape47, Shape48,
Shape49, Shape50, Shape51, Shape52, Shape53, Shape54, Shape55, Shape56,
Shape57, Shape58, Shape59, Shape60, Shape61, Shape62, Shape63, Shape64,
Shape65, Shape66, Shape67, Shape68, Shape69, Shape70, Shape71, Shape72,
Shape73, Shape74, Shape75, Shape76, Shape77, Shape78, Shape79, Shape80
};
// initialize NES colors
    for (int i=0; i<64; i++) {
        int pi = i << 2;
        NESColorBoxes[i]->Brush->Color = (TColor)(NESPalette[pi] | (NESPalette[pi+1] << 8) | (NESPalette[pi+2] << 16));
    }
    ColorSelect = Shape1;
}
//---------------------------------------------------------------------------
void __fastcall TPalEditForm::Shape16MouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
    ColorSelect = (TShape *)Sender;
    Shape81->Left = ColorSelect->Left;
    Shape81->Top = ColorSelect->Top - 8;
}
//---------------------------------------------------------------------------

void __fastcall TPalEditForm::Shape17MouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
    ColorSelect->Brush->Color = ((TShape *)Sender)->Brush->Color;
    MainForm->AreaPalette[ColorSelect->Tag] = (BYTE)((TShape *)Sender)->Tag;
    MainForm->AreaModified = true;
    if (MacroEditForm->Visible) {
        SetNESPalette(&MacroEditForm->MacroBmp, MainForm->AreaPalette);
        SetNESPalette(&MacroEditForm->CHRBmp, MainForm->AreaPalette);
        MacroEditForm->FormPaint(Sender);
    }
    if (AreaEditForm->Visible) {
        SetNESPalette(&AreaEditForm->AreaBmp, MainForm->AreaPalette);
        SetNESPalette(&AreaEditForm->SelectBmp, MainForm->AreaPalette);
        SetNESPalette(&AreaEditForm->MacroBmp, MainForm->AreaPalette);
        AreaEditForm->FormPaint(Sender);
    }
}
//---------------------------------------------------------------------------

void __fastcall TPalEditForm::FormShow(TObject *Sender)
{
// init palette color boxes
TShape *PalColorBoxes[32] = {
    Shape1, Shape2, Shape3, Shape4,
    Shape5, Shape6, Shape7, Shape8,
    Shape9, Shape10, Shape11, Shape12,
    Shape13, Shape14, Shape15, Shape16,
    Shape82, Shape83, Shape84, Shape85,
    Shape86, Shape87, Shape88, Shape89,
    Shape90, Shape91, Shape92, Shape93,
    Shape94, Shape95, Shape96, Shape97
};
    for (int i=0; i<32; i++) {
        int pi = MainForm->AreaPalette[i] << 2;
        PalColorBoxes[i]->Brush->Color = (TColor)(NESPalette[pi] | (NESPalette[pi+1] << 8) | (NESPalette[pi+2] << 16));
    }
}
//---------------------------------------------------------------------------

void __fastcall TPalEditForm::SetNESPalette(Bitmap256 *bmp, BYTE *nespal)
{
    for (int i=0; i<32; i++)    // set 32 colors
    {
        int pi = nespal[i] << 2;
        bmp->bminfo.bmiColors[i].rgbBlue = NESPalette[pi + 2];
        bmp->bminfo.bmiColors[i].rgbGreen = NESPalette[pi + 1];
        bmp->bminfo.bmiColors[i].rgbRed = NESPalette[pi + 0];
        bmp->bminfo.bmiColors[i].rgbReserved = 0;
    }
}
void __fastcall TPalEditForm::FormHide(TObject *Sender)
{
    MainForm->PaletteEditor1->Checked = false;
}
//---------------------------------------------------------------------------

