#ifndef __BMP256_H__
#define __BMP256_H__
typedef struct {
    BITMAPINFOHEADER bmiHeader;
    RGBQUAD          bmiColors[256];
    } BITMAPINFO256;

typedef struct {
void *bmptr;
void *bmhnd;
BITMAPINFO256 bminfo;
} Bitmap256;

void Create256ColorBitmap(Bitmap256 *bmp, int xres, int yres, HDC hdc);
void Create256ColorBitmap(Bitmap256 *bmp, int xres, int yres, HDC hdc)
{
    // Set up bitmap header
    bmp->bminfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmp->bminfo.bmiHeader.biWidth = xres;
    bmp->bminfo.bmiHeader.biHeight = -yres;
    bmp->bminfo.bmiHeader.biPlanes = 1;
    bmp->bminfo.bmiHeader.biBitCount = 8;
    bmp->bminfo.bmiHeader.biCompression = BI_RGB;
    bmp->bminfo.bmiHeader.biSizeImage = 0;
    bmp->bminfo.bmiHeader.biClrUsed = 0;
    bmp->bminfo.bmiHeader.biClrImportant = 0;
    // Create bitmap
    bmp->bmhnd = CreateDIBSection(hdc,
                                    (BITMAPINFO *)&bmp->bminfo,
                                    DIB_RGB_COLORS,
                                    &bmp->bmptr,
                                    NULL,
                                    NULL);
}
#endif  // __BMP256_H__
