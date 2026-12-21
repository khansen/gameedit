//---------------------------------------------------------------------------
#ifndef gameeditH
#define gameeditH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Menus.hpp>
#include <Dialogs.hpp>
//---------------------------------------------------------------------------
class TMainForm : public TForm
{
__published:	// IDE-managed Components
    TMainMenu *MainMenu;
    TMenuItem *File1;
    TMenuItem *Exit1;
    TMenuItem *View1;
    TMenuItem *MacroEditor1;
    TMenuItem *PaletteEditor1;
    TMenuItem *AreaEditor1;
    TOpenDialog *OpenDialog;
    TMenuItem *NewArea1;
    TMenuItem *LoadArea1;
    TMenuItem *SaveArea1;
    TMenuItem *SaveAreaAs1;
    TSaveDialog *SaveDialog;
    TMenuItem *Zoom1;
    TMenuItem *N121;
    TMenuItem *N111;
    TMenuItem *N221;
    TMenuItem *N441;
    TMenuItem *N881;
    TMenuItem *Edit1;
    TMenuItem *InsertObject1;
    TMenuItem *DeleteObject1;
    TMenuItem *N1;
    TMenuItem *N2;
    TMenuItem *ResizeArea1;
    TMenuItem *EditObjProps;
    void __fastcall AreaEditor1Click(TObject *Sender);
    void __fastcall MacroEditor1Click(TObject *Sender);
    void __fastcall PaletteEditor1Click(TObject *Sender);
    void __fastcall Exit1Click(TObject *Sender);
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall LoadArea1Click(TObject *Sender);
    void __fastcall NewArea1Click(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SaveArea1Click(TObject *Sender);
    void __fastcall SaveAreaAs1Click(TObject *Sender);
    void __fastcall File1Click(TObject *Sender);
    void __fastcall N441Click(TObject *Sender);
    void __fastcall InsertObject1Click(TObject *Sender);
    void __fastcall DeleteObject1Click(TObject *Sender);
    void __fastcall ResizeArea1Click(TObject *Sender);
    void __fastcall EditObjPropsClick(TObject *Sender);
private:	// User declarations
public:		// User declarations
    unsigned __int64 BitPatterns[8][256];
    __fastcall TMainForm(TComponent* Owner);
    void __fastcall SaveArea(AnsiString FileName);
    bool __fastcall LoadAreaData(void);
    BYTE AreaWidth, AreaHeight;
    AnsiString AreaFileName;
    AnsiString CHRFileName;
    AnsiString PalFileName;
    bool AreaLoaded, AreaModified;
    BYTE AreaRooms[64*128]; // max. 128 rooms
    BYTE AreaObjects[33*128];   // max. 8 objects per room
    BYTE AreaCHR[16*256];   // 256 tiles
    BYTE AreaPalette[32];   // 32-color NES palette
    BYTE AreaMacros[16*128];// 128 macros
    BYTE AreaMacroAttribs[128];
    BYTE AreaMacroWalkabilities[4*128];
};
//---------------------------------------------------------------------------
extern PACKAGE TMainForm *MainForm;
//---------------------------------------------------------------------------
#endif
