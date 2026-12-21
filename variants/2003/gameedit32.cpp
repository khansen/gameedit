//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop
USERES("gameedit32.res");
USEFORM("gameedit.cpp", MainForm);
USEFORM("areaedit.cpp", AreaEditForm);
USEFORM("macroedit.cpp", MacroEditForm);
USEFORM("paledit.cpp", PalEditForm);
USEFORM("createarea.cpp", NewAreaForm);
USEFORM("ResizeDlg.cpp", ResizeDialog);
USEFORM("warpPropDlg.cpp", WarpPropertiesDialog);
//---------------------------------------------------------------------------
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    try
    {
        Application->Initialize();
        Application->CreateForm(__classid(TMainForm), &MainForm);
        Application->CreateForm(__classid(TAreaEditForm), &AreaEditForm);
        Application->CreateForm(__classid(TMacroEditForm), &MacroEditForm);
        Application->CreateForm(__classid(TPalEditForm), &PalEditForm);
        Application->CreateForm(__classid(TNewAreaForm), &NewAreaForm);
        Application->CreateForm(__classid(TResizeDialog), &ResizeDialog);
        Application->CreateForm(__classid(TWarpPropertiesDialog), &WarpPropertiesDialog);
        Application->Run();
    }
    catch (Exception &exception)
    {
        Application->ShowException(&exception);
    }
    return 0;
}
//---------------------------------------------------------------------------
