//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "bmp256.h"
#include "gameedit.h"
#include "areaedit.h"
#include "paledit.h"
#include "macroedit.h"
#include "warpPropDlg.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TAreaEditForm *AreaEditForm;
//---------------------------------------------------------------------------
__fastcall TAreaEditForm::TAreaEditForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TAreaEditForm::FormCreate(TObject *Sender)
{
    HDC hdc = GetDC(AreaEditForm->Handle);
    Create256ColorBitmap(&AreaBmp, 512, 512, hdc);
    Create256ColorBitmap(&SelectBmp, 32, 192, hdc);
    Create256ColorBitmap(&MacroBmp, 32, 32, hdc);
    ReleaseDC(AreaEditForm->Handle, hdc);
    isDrawing = false;
    isMovingObject = false;
}
//---------------------------------------------------------------------------
void __fastcall TAreaEditForm::FormDestroy(TObject *Sender)
{
    if (AreaBmp.bmhnd)
        DeleteObject(AreaBmp.bmhnd);
    if (SelectBmp.bmhnd)
        DeleteObject(SelectBmp.bmhnd);
    if (MacroBmp.bmhnd)
        DeleteObject(MacroBmp.bmhnd);
}
//---------------------------------------------------------------------------
void __fastcall TAreaEditForm::FormPaint(TObject *Sender)
{
HDC WinHDC = GetDC(AreaEditForm->Handle);
StretchDIBits(WinHDC,
                AreaLabel->Left,
                AreaLabel->Top,
                512,
                512,
                0,
                0,
                512,
                512,
                AreaBmp.bmptr,
                (BITMAPINFO *) &AreaBmp.bminfo,
                DIB_RGB_COLORS,
                SRCCOPY);
StretchDIBits(WinHDC,
                SelectLabel->Left,
                SelectLabel->Top,
                64,
                384,
                0,
                0,
                32,
                192,
                SelectBmp.bmptr,
                (BITMAPINFO *) &SelectBmp.bminfo,
                DIB_RGB_COLORS,
                SRCCOPY);
StretchDIBits(WinHDC,
                MacroLabel->Left,
                MacroLabel->Top,
                88,
                88,
                0,
                0,
                32,
                32,
                MacroBmp.bmptr,
                (BITMAPINFO *) &MacroBmp.bminfo,
                DIB_RGB_COLORS,
                SRCCOPY);
ReleaseDC(AreaEditForm->Handle, WinHDC);
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::RenderScreen(void)
{
    int my = MapOfsY;
    int ry = RoomOfsY;
    for (int y=0; y<16*step; y++) {
        int mx = MapOfsX;
        int rx = RoomOfsX;
        for (int x=0; x<16*step; x++) {
            BYTE *RoomData = &MainForm->AreaRooms[(mx<<6)+((my<<6)*MainForm->AreaWidth)];
            DrawMacro(RoomData[rx+(ry<<3)], &AreaBmp, x, y, step);
//
            BYTE *ObjectData = &MainForm->AreaObjects[(mx*33)+(my*33*MainForm->AreaWidth)];
            for (int i=0; i<ObjectData[0]; i++) {
                int opos = ObjectData[(i*4)+2];
                int ox = opos & 0x0F;
                int oy = opos >> 4;
                if ((rx == (ox >> 1)) && (ry == (oy >> 1))) {
                    // draw object
                    ox &= 1;
                    ox += x<<1;
                    oy &= 1;
                    oy += y<<1;
                    int bmpos = ((ox << 4)/step) + ((oy * (AreaBmp.bminfo.bmiHeader.biWidth<<4))/step);
                    for (int j=0; j<16/step; j++) {
                        for (int k=0; k<16/step; k++) {
                            ((unsigned char *)AreaBmp.bmptr)[bmpos+k] = 3;
                        }
                        bmpos += AreaBmp.bminfo.bmiHeader.biWidth;
                    }
                }
            }
//
            rx = (rx+1) & 7;
            if (rx == 0)
                mx++;
        }
        ry = (ry+1) & 7;
        if (ry == 0)
            my++;
    }
    FormPaint(this);
}

//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::DrawMacro(BYTE MacroNum, Bitmap256 *bmp, int px, int py, double step)
{
    BYTE *MacroData = &MainForm->AreaMacros[MacroNum << 4];
    BYTE MacroAttribs = MainForm->AreaMacroAttribs[MacroNum];
    int bmpos = ((px << 5)/step) + ((py * (bmp->bminfo.bmiHeader.biWidth<<5))/step);
    int pal;
    unsigned __int64 paladd;
    unsigned __int64 tilerow;
    unsigned char *tiledata;
    int xbmpos;
    for (int y=0; y<4; y++) {   // draw four rows of tiles
        for (int x=0; x<4; x++) {   // draw four tiles
            BYTE *Tile = &MainForm->AreaCHR[MacroData[(y<<2)+x]<<4];
            pal = (MacroAttribs >> (((y & 2) << 1) + (x & 2))) & 3;
            paladd = (pal << 2) | ((pal << 2) << 8) | ((pal << 2) << 16) | ((pal << 2) << 24);
            paladd += paladd * 4294967296;
            xbmpos = bmpos + (x*(8/step));
            for (double z=0; z<8; z+=step) {
                tilerow = MainForm->BitPatterns[0][Tile[(int)z]] | MainForm->BitPatterns[1][Tile[(int)z+8]] | paladd;
                tiledata = (unsigned char *)&tilerow;
                int i=0;
                for (double w=0; w<8; w+=step) {
                    ((unsigned char *)bmp->bmptr)[xbmpos+i++] = tiledata[(int)w];
                }
                xbmpos += bmp->bminfo.bmiHeader.biWidth;
            }
        }
        bmpos += bmp->bminfo.bmiHeader.biWidth * (8/step);
    }
}

//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::FormKeyDown(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
    switch (Key) {
        case VK_LEFT:
        if (RoomOfsX == 0) {
            if (MapOfsX == 0)
                break;
            MapOfsX--;
            }
        RoomOfsX = (BYTE)((RoomOfsX-1) & 7);
        AreaScrollBarX->Position = (MapOfsX << 3) | RoomOfsX;
        break;

        case VK_UP:
        if (RoomOfsY == 0) {
            if (MapOfsY == 0)
                break;
            MapOfsY--;
            }
        RoomOfsY = (BYTE)((RoomOfsY-1) & 7);
        AreaScrollBarY->Position = (MapOfsY << 3) | RoomOfsY;
        break;

        case VK_RIGHT:
        if (RoomOfsX == 0) {
//            if (MapOfsX == MainForm->AreaWidth-1)
            if (AreaScrollBarX->Position == AreaScrollBarX->Max)
                break;
            }
        RoomOfsX = (BYTE)((RoomOfsX+1) & 7);
        if (RoomOfsX == 0) {
            MapOfsX++;
        }
        AreaScrollBarX->Position = (MapOfsX << 3) | RoomOfsX;
        break;

        case VK_DOWN:
        if (RoomOfsY == 0) {
//            if (MapOfsY == MainForm->AreaHeight-1)
            if (AreaScrollBarY->Position == AreaScrollBarY->Max)
                break;
        }
        RoomOfsY = (BYTE)((RoomOfsY+1) & 7);
        if (RoomOfsY == 0) {
            MapOfsY++;
        }
        AreaScrollBarY->Position = (MapOfsY << 3) | RoomOfsY;
        break;

        case VK_PRIOR:
        for (int i=0; i<8; i++) {
            if (RoomOfsY == 0) {
                if (MapOfsY == 0)
                    break;
                MapOfsY--;
                }
            RoomOfsY = (BYTE)((RoomOfsY-1) & 7);
        }
        AreaScrollBarY->Position = (MapOfsY << 3) | RoomOfsY;
        break;

        case VK_NEXT:
        for (int i=0; i<8; i++) {
            if (RoomOfsY == 0) {
                if (AreaScrollBarY->Position == AreaScrollBarY->Max)
                    break;
            }
            RoomOfsY = (BYTE)((RoomOfsY+1) & 7);
            if (RoomOfsY == 0) {
                MapOfsY++;
            }
        }
        AreaScrollBarY->Position = (MapOfsY << 3) | RoomOfsY;
        break;

        case VK_HOME:
        AreaScrollBarX->Position = 0;
        if (Shift.Contains(ssCtrl)) {
            AreaScrollBarY->Position = 0;
        }
        break;

        case VK_END:
        AreaScrollBarX->Position = AreaScrollBarX->Max;
        if (Shift.Contains(ssCtrl)) {
            AreaScrollBarY->Position = AreaScrollBarY->Max;
        }
        break;
    }
}
//---------------------------------------------------------------------------
void __fastcall TAreaEditForm::FormShow(TObject *Sender)
{
    step = 0.5;
    PalEditForm->SetNESPalette(&AreaBmp, MainForm->AreaPalette);
    PalEditForm->SetNESPalette(&SelectBmp, MainForm->AreaPalette);
    PalEditForm->SetNESPalette(&MacroBmp, MainForm->AreaPalette);
    DrawMacro(CurrentMacro, &MacroBmp, 0, 0, 1);
    DrawSelection();
    RenderScreen();
}
//---------------------------------------------------------------------------
void __fastcall TAreaEditForm::AreaLabelMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
    // figure out room & map coordinates
    int sx = X / (32/step);
    int sy = Y  / (32/step);
    int rx = RoomOfsX;
    int ry = RoomOfsY;
    int mx = MapOfsX;
    int my = MapOfsY;
    for (int i=0; i<sx; i++) {
        rx = (rx+1) & 7;
        if (rx == 0)
            mx++;
    }
    for (int j=0; j<sy; j++) {
        ry = (ry+1) & 7;
        if (ry == 0)
            my++;
    }

    BYTE *RoomData = &MainForm->AreaRooms[(mx<<6)+((my<<6)*MainForm->AreaWidth)];
    BYTE *ObjectData = &MainForm->AreaObjects[(mx*33)+(my*33*MainForm->AreaWidth)];
    if (Button == mbLeft) {
        //
        if (!isMovingObject) {
            // check if an object was clicked
            for (int i=0; i<ObjectData[0]; i++) {
                int opos = ObjectData[(i*4)+2];
                int ox = opos & 0x0F;
                int oy = opos >> 4;
                if ((rx == (ox >> 1)) && (ry == (oy >> 1))) {
                    // start moving object
                    isMovingObject = true;
                    selobjdata = ObjectData;
                    selobjindex = i;
                }
            }
        //
            if (!isMovingObject) {
                // no object clicked, begin background drawing
                isDrawing = true;
                RoomData[(rx)+(ry<<3)] = CurrentMacro;
                RenderScreen();
                MainForm->AreaModified = true;
            }
        }
        else {
            // move the selected object
            int ox = rx << 1;
            ox |= ((int)(X / (16/step))) & 1;
            int oy = ry << 1;
            oy |= ((int)(Y / (16/step))) & 1;
            if (selobjdata != ObjectData) { // move object to different room
                // append object to new room
                int newindex = ObjectData[0]++;
                ObjectData[1+(newindex*4)] = selobjdata[1+(selobjindex*4)];
                ObjectData[2+(newindex*4)] = selobjdata[2+(selobjindex*4)];
                ObjectData[3+(newindex*4)] = selobjdata[3+(selobjindex*4)];
                ObjectData[4+(newindex*4)] = selobjdata[4+(selobjindex*4)];
                // delete object from old room
                for (int a=selobjindex+1; a<selobjdata[0]; a++) {
                    selobjdata[1+((a-1)*4)] = selobjdata[1+(a*4)];
                    selobjdata[2+((a-1)*4)] = selobjdata[2+(a*4)];
                    selobjdata[3+((a-1)*4)] = selobjdata[3+(a*4)];
                    selobjdata[4+((a-1)*4)] = selobjdata[4+(a*4)];
                }
                selobjdata[0]--;
                // update pointer
                selobjdata = ObjectData;
                selobjindex = newindex;
            }
            selobjdata[2+(selobjindex*4)] = (BYTE)((oy << 4) | ox);
            RenderScreen();
            MainForm->AreaModified = true;
        }
    }
    else if (Button == mbRight) {
        if (isMovingObject) {
            // change object type
            Shift.Contains(ssShift) ? selobjdata[1+(selobjindex*4)]-- : selobjdata[1+(selobjindex*4)]++;
            MainForm->AreaModified = true;
        }
        else {
            // select macro
            CurrentMacro = RoomData[(rx)+(ry<<3)];
            DrawMacro(CurrentMacro, &MacroBmp, 0, 0, 1);
            FormPaint(Sender);
        }
    }

    // show status bar info
    static char buf[256];
    if (!isMovingObject) {
        wsprintf(buf, "Map X: %d | Map Y: %d | Room X: %d | Room Y: %d", mx, my, rx, ry);
    }
    else {
        wsprintf(buf, "Pos X: %d | Pos Y: %d | Type: %d", selobjdata[2+(selobjindex*4)] & 0x0F, selobjdata[2+(selobjindex*4)] >> 4, selobjdata[1+(selobjindex*4)]);
    }
    AreaStatusBar->SimpleText = buf;
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::AreaLabelMouseMove(TObject *Sender,
      TShiftState Shift, int X, int Y)
{
    if (isDrawing || isMovingObject) {
        if (X < 0)
            X = 0;
        else if (X > 511)
            X = 511;
        if (Y < 0)
            Y = 0;
        else if (Y > 511)
            Y = 511;
        AreaLabelMouseDown(Sender, mbLeft, Shift, X, Y);
    }

    // figure out room & map coordinates
    int sx = X / (32/step);
    int sy = Y  / (32/step);
    int rx = RoomOfsX;
    int ry = RoomOfsY;
    int mx = MapOfsX;
    int my = MapOfsY;
    for (int i=0; i<sx; i++) {
        rx = (rx+1) & 7;
        if (rx == 0)
            mx++;
    }
    for (int j=0; j<sy; j++) {
        ry = (ry+1) & 7;
        if (ry == 0)
            my++;
    }
    // show status bar info
    static char buf[256];
    if (!isMovingObject) {
        wsprintf(buf, "Map X: %d | Map Y: %d | Room X: %d | Room Y: %d", mx, my, rx, ry);
    }
    else {
        wsprintf(buf, "Pos X: %d | Pos Y: %d | Type: %d", selobjdata[2+(selobjindex*4)] & 0x0F, selobjdata[2+(selobjindex*4)] >> 4, selobjdata[1+(selobjindex*4)]);
    }
    AreaStatusBar->SimpleText = buf;
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::AreaLabelMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
    if (Button == mbLeft) {
        isDrawing = false;
        isMovingObject = false;
    }
    else if (Button == mbRight) {
        isDrawing = false;
    }
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::SelectLabelMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
    int ty = Y >> 6;
    if (Button == mbLeft) {
        CurrentMacro = (BYTE)(ScrollBar->Position+ty);
        DrawMacro(CurrentMacro, &MacroBmp, 0, 0, 1);
        FormPaint(Sender);
    }
    else if (Button == mbRight) {
        MacroEditForm->ScrollBar->Position = ScrollBar->Position+ty;
    }
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::ScrollBarChange(TObject *Sender)
{
    DrawSelection();
    FormPaint(this);
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::DrawSelection(void)
{
    for (int i=0; i<6; i++) {
        DrawMacro((BYTE)(ScrollBar->Position+i), &SelectBmp, 0, i, 1);
    }
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::AreaScrollBarYChange(TObject *Sender)
{
    MapOfsY = (BYTE)(AreaScrollBarY->Position >> 3);
    RoomOfsY = (BYTE)(AreaScrollBarY->Position & 7);
    RenderScreen();
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::AreaScrollBarXChange(TObject *Sender)
{
    MapOfsX = (BYTE)(AreaScrollBarX->Position >> 3);
    RoomOfsX = (BYTE)(AreaScrollBarX->Position & 7);
    RenderScreen();
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::FormHide(TObject *Sender)
{
    MainForm->AreaEditor1->Checked = false;
}
//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::DeleteSelectedObject(void)
{
    if (selobjdata != NULL) {
        for (int a=selobjindex+1; a<selobjdata[0]; a++) {
            selobjdata[1+((a-1)*4)] = selobjdata[1+(a*4)];
            selobjdata[2+((a-1)*4)] = selobjdata[2+(a*4)];
            selobjdata[3+((a-1)*4)] = selobjdata[3+(a*4)];
            selobjdata[4+((a-1)*4)] = selobjdata[4+(a*4)];
        }
        selobjdata[0]--;
        selobjdata = NULL;
        RenderScreen();
        MainForm->AreaModified = true;
    }
}

//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::InsertObject(void)
{
    // figure out room & map coordinates
    int sx = 4;
    int sy = 4;
    int rx = RoomOfsX;
    int ry = RoomOfsY;
    int mx = MapOfsX;
    int my = MapOfsY;
    for (int i=0; i<sx; i++) {
        rx = (rx+1) & 7;
        if (rx == 0)
            mx++;
    }
    for (int j=0; j<sy; j++) {
        ry = (ry+1) & 7;
        if (ry == 0)
            my++;
    }
    BYTE *ObjectData = &MainForm->AreaObjects[(mx*33)+(my*33*MainForm->AreaWidth)];
    if (ObjectData[0] < 8) {
        int index = ObjectData[0]++;
        ObjectData[1+(index*4)] = 0;    // default object type
        ObjectData[2+(index*4)] = (BYTE)((rx << 1) | (ry << 5)); // default position
        ObjectData[3+(index*4)] = 0;
        ObjectData[4+(index*4)] = 0;
        RenderScreen();
        MainForm->AreaModified = true;
    }
    else {
        Application->MessageBox("Can't fit more objects in this room.", "NES Game Editor", MB_OK);
    }
}

//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::EditObjectProperties(void) {
    if (selobjdata != NULL) {
        WarpPropertiesDialog->SetByte1(selobjdata[3+(selobjindex*4)]);
        WarpPropertiesDialog->SetByte2(selobjdata[4+(selobjindex*4)]);
        if (WarpPropertiesDialog->ShowModal() == mrOk) {
            selobjdata[3+(selobjindex*4)] = WarpPropertiesDialog->GetByte1();
            selobjdata[4+(selobjindex*4)] = WarpPropertiesDialog->GetByte2();
            MainForm->AreaModified = true;
        }
    }
}

//---------------------------------------------------------------------------

void __fastcall TAreaEditForm::Init(void)
{
    selobjdata = NULL;
    MapOfsX = 0;
    MapOfsY = 0;
    RoomOfsX = 0;
    RoomOfsY = 0;
    CurrentMacro = 0;
    AreaScrollBarX->Position = 0;
    AreaScrollBarY->Position = 0;
    ScrollBar->Position = 0;
}
