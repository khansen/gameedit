//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "bmp256.h"
#include "macroedit.h"
#include "paledit.h"
#include "gameedit.h"
#include "areaedit.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TMacroEditForm *MacroEditForm;
//---------------------------------------------------------------------------
__fastcall TMacroEditForm::TMacroEditForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TMacroEditForm::FormCreate(TObject *Sender)
{
    HDC hdc = GetDC(MacroEditForm->Handle);
    Create256ColorBitmap(&MacroBmp, 32, 32, hdc);
    Create256ColorBitmap(&CHRBmp, 128, 128, hdc);
    ReleaseDC(MacroEditForm->Handle, hdc);
    CurrentMacro = 0;
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::FormDestroy(TObject *Sender)
{
    if (MacroBmp.bmhnd)
        DeleteObject(MacroBmp.bmhnd);
    if (CHRBmp.bmhnd)
        DeleteObject(CHRBmp.bmhnd);
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::FormShow(TObject *Sender)
{
    PalEditForm->SetNESPalette(&MacroBmp, MainForm->AreaPalette);
    PalEditForm->SetNESPalette(&CHRBmp, MainForm->AreaPalette);
    // render CHR
    int bmpos = 0;
    for (int y=0; y<256; y+=16) {
        for (int x=0; x<16; x++) {
            BYTE *Tile = &MainForm->AreaCHR[(x+y)<<4];
            for (int z=0; z<8; z++) {
                ((unsigned __int64 *)CHRBmp.bmptr)[bmpos + x + (z << 4)] = MainForm->BitPatterns[0][Tile[z]]
                                                                       | MainForm->BitPatterns[1][Tile[z+8]];
            }
        }
        bmpos += 128;
    }
    // render macro
    AreaEditForm->DrawMacro(CurrentMacro, &MacroBmp, 0, 0, 1);
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::FormPaint(TObject *Sender)
{
    HDC WinHDC = GetDC(MacroEditForm->Handle);
    StretchDIBits(WinHDC,
                    MacroLabel->Left,
                    MacroLabel->Top,
                    128,
                    128,
                    0,
                    0,
                    32,
                    32,
                    MacroBmp.bmptr,
                    (BITMAPINFO *) &MacroBmp.bminfo,
                    DIB_RGB_COLORS,
                    SRCCOPY);
    StretchDIBits(WinHDC,
                    CHRLabel->Left,
                    CHRLabel->Top,
                    256,
                    256,
                    0,
                    0,
                    128,
                    128,
                    CHRBmp.bmptr,
                    (BITMAPINFO *) &CHRBmp.bminfo,
                    DIB_RGB_COLORS,
                    SRCCOPY);
    ReleaseDC(MacroEditForm->Handle, WinHDC);
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::CHRLabelMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
    CurrentTile = (BYTE)((X>>4)+(Y&0xF0));
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::ScrollBarChange(TObject *Sender)
{
    CurrentMacro = (BYTE)ScrollBar->Position;
    AreaEditForm->DrawMacro(CurrentMacro, &MacroBmp, 0, 0, 1);
    FormPaint(Sender);
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::MacroLabelMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
    int tx = X >> 5;
    int ty = Y >> 5;
    if (Button == mbLeft) {
        MainForm->AreaMacros[(CurrentMacro<<4)+(ty<<2)+tx] = CurrentTile;
        isDrawing = true;
        AreaEditForm->DrawMacro(CurrentMacro, &MacroBmp, 0, 0, 1);
        FormPaint(Sender);
        if (AreaEditForm->Visible) {
            if (CurrentMacro >= AreaEditForm->ScrollBar->Position &&
                CurrentMacro < AreaEditForm->ScrollBar->Position+6)
                AreaEditForm->DrawSelection();
            if (CurrentMacro == AreaEditForm->CurrentMacro)
                AreaEditForm->DrawMacro(CurrentMacro, &AreaEditForm->MacroBmp, 0, 0, 1);
            AreaEditForm->RenderScreen();
        }
        MainForm->AreaModified = true;
    }
    else if (Button == mbRight) {
        Sector = (tx >> 1) | (ty & 2);
        int pal = (MainForm->AreaMacroAttribs[CurrentMacro] >> (Sector << 1)) & 3;
        switch (pal) {
            case 0:
            N01->Checked = true;
            break;
            case 1:
            N11->Checked = true;
            break;
            case 2:
            N21->Checked = true;
            break;
            case 3:
            N31->Checked = true;
            break;
        }
        int walk = MainForm->AreaMacroWalkabilities[(CurrentMacro<<2)+Sector];
        switch (walk) {
            case 8:
            Walkthrough1->Checked = true;
            break;
            case 13:
            Solid1->Checked = true;
            break;
            case 11:
            Solidontop1->Checked = true;
            break;
            case 9:
            Ladder1->Checked = true;
            break;
            case 10:
            Door1->Checked = true;
            break;
            case 0:
            N45angle1->Checked = true;
            break;
            case 1:
            N135angle1->Checked = true;
            break;
            case 2:
            N30anglelowerhalf1->Checked = true;
            break;
            case 3:
            N150anglelowerhalf1->Checked = true;
            break;
            case 4:
            N30angleupperhalf1->Checked = true;
            break;
            case 5:
            N150angleupperhalf1->Checked = true;
            break;
        }
    }
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::MacroLabelMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
    isDrawing = false;
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::MacroLabelMouseMove(TObject *Sender,
      TShiftState Shift, int X, int Y)
{
    if (isDrawing) {
        if (X < 0)
            X = 0;
        else if (X > 127)
            X = 127;
        if (Y < 0)
            Y = 0;
        else if (Y > 127)
            Y = 127;
        MacroLabelMouseDown(Sender, mbLeft, Shift, X, Y);
    }
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::FormHide(TObject *Sender)
{
    MainForm->MacroEditor1->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::N31Click(TObject *Sender)
{
    // change palette of current sector
    BYTE masks[4] = { 0xFC, 0xF3, 0xCF, 0x3F };
    int pal = ((TMenuItem *)Sender)->Tag;
    MainForm->AreaMacroAttribs[CurrentMacro] &= masks[Sector];
    MainForm->AreaMacroAttribs[CurrentMacro] |= (BYTE)(pal << (Sector << 1));
    AreaEditForm->DrawMacro(CurrentMacro, &MacroBmp, 0, 0, 1);
    FormPaint(Sender);
    if (AreaEditForm->Visible) {
        if (CurrentMacro >= AreaEditForm->ScrollBar->Position &&
            CurrentMacro < AreaEditForm->ScrollBar->Position+6)
            AreaEditForm->DrawSelection();
        if (CurrentMacro == AreaEditForm->CurrentMacro)
            AreaEditForm->DrawMacro(CurrentMacro, &AreaEditForm->MacroBmp, 0, 0, 1);
        AreaEditForm->RenderScreen();
    }
    MainForm->AreaModified = true;
}
//---------------------------------------------------------------------------

void __fastcall TMacroEditForm::Solidontop1Click(TObject *Sender)
{
    // change walkability of current sector
    int walk = ((TMenuItem *)Sender)->Tag;
    MainForm->AreaMacroWalkabilities[(CurrentMacro<<2)+Sector] = (BYTE)walk;
    MainForm->AreaModified = true;
}
//---------------------------------------------------------------------------

