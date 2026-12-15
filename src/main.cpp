#include <chrono>
#include <cmath>
#include <SDL3/SDL.h>
#include <filesystem>
#include <thread>

#include <matplotlibcpp.h>

#include "wavstreamer.hpp"
#include "main.hpp"

namespace plt = matplotlibcpp;

extern "C"
{
    #include <emu.h>

    #include <zavrsni-h5/pedals/pedal.h>
    #include <zavrsni-h5/dsp.h>
    #include <zavrsni-h5/gfx/gfx.h>
    #include <zavrsni-h5/ui/ui_common.h>
    #include <zavrsni-h5/gfx/st7920.h>
    #include <zavrsni-h5/screens/pedalboard.h>
    #include <zavrsni-h5/input.h>
    #include <zavrsni-h5/screens/textedit.h>

    #include <zavrsni-h5/pedals/pedal_eq.h>

    #include <fftw3.h>
}

#define LCD_SPI_FRAME_SIZE (64 * (7 + 32))

constexpr int LCD_WIDTH  = 128;
constexpr int LCD_HEIGHT = 64;

constexpr u32 LCD_COLOR_BACK  = 0x0F2AD6FF;
constexpr u32 LCD_COLOR_FRONT = 0xE4EBA0FF;

const bool DSP_WavTest = true;

static std::thread wavThread;

void        EMU_UpdateLCD(uint8_t *spiFrame, SDL_Texture *texture);
static void EMU_WAVPlay();
static void EMU_PlotFFT(f32 *buf, int n);

#define TEST_IO 0

int main()
{
    #if TEST_IO

    DSP_Init();
    Pedal_RegisterPedals();
    Pedalboard_Init();

    void* serialized;
    Pedalboard_StateSerialize(&serialized);

    Pedalboard_StateDeserialize(serialized);

    return 0;
    #endif

    #if TEST_TRANSFER_FUNC

    DSP_WorkBuf[0] = 1;

    Pedal_RegisterPedals();

    Pedal_Eq *eq = (Pedal_Eq *) Pedal_Registry[PEDAL_ID_EQ].instances;
    Pedal_EqBandUpdateByFreq(eq, 50, 0.1, 10);
    Pedal_EqBandUpdateByFreq(eq, 400, 2, 10);
    Pedal_EqBandUpdateByFreq(eq, 1600, 10, 10);

    Pedal_EqProcessAudio(eq);

    EMU_PlotFFT(DSP_WorkBuf, DSP_CHUNK_SIZE);

    plt::show();

    return 0;
    #else
    #endif

    SDL_Init(SDL_INIT_VIDEO);

    int  scale  = 5;
    auto window = SDL_CreateWindow("STM32 DSP Tester", LCD_WIDTH * scale, LCD_HEIGHT * scale, 0);

    auto renderer = SDL_CreateRenderer(window, NULL);

    auto      run = true;
    SDL_Event ev;

    constexpr int TARGET_FRAMETIME_US = 1'000'000 / 60;

    auto screenTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR32, SDL_TEXTUREACCESS_STREAMING, LCD_WIDTH, LCD_HEIGHT);
    SDL_SetTextureScaleMode(screenTexture, SDL_SCALEMODE_NEAREST);

    #if IS_EMU
    EMU_Init();
    #endif

    ST7920_Init();
    DSP_Init();
    EMU_WAVPlay();

    Pedal_RegisterPedals();
    Pedalboard_Init();

    #define TEST_EQ 0

    #if TEST_EQ
    Pedalboard_ClearSlot(0);
    Pedalboard_InsertNew(0, PEDAL_ID_EQ);

    Fx_EqBand *bands = ((Pedal_Eq *) Pedalboard_Pedals[0])->fxInstance.bands;

    bands[0].gain = DB_0;
    bands[1].gain = DB_N20;
    bands[2].gain = DB_6;
    bands[3].gain = DB_20;

    Pedalboard_SelectedPedalIndex = 0;
    UI_CurrentScreenId            = UI_SCR_PEDAL_EDIT;
    #endif

    #define TEST_NGT 0
    #if TEST_NGT
    Pedalboard_ClearSlot(0);
    Pedalboard_InsertNew(0, PEDAL_ID_NOISEGATE);

    Pedalboard_SelectedPedalIndex = 0;
    UI_CurrentScreenId            = UI_SCR_PEDAL_EDIT;
    #endif

    #define TEST_DS 0
    #if TEST_DS
    Pedalboard_ClearSlot(0);
    Pedalboard_InsertNew(0, PEDAL_ID_DISTORSION);

    Pedalboard_SelectedPedalIndex = 0;
    UI_CurrentScreenId            = UI_SCR_PEDAL_EDIT;
    #endif

    #define TEST_EDIT 0
    #if TEST_EDIT
    UI_CurrentScreenId = UI_SCR_PEDALBOARD_EDIT;
    #endif

    #define TEST_TEXT_EDIT 0
    #if TEST_TEXT_EDIT
    UI_CurrentScreenId = UI_SCR_TEXT_EDIT;
    TextEdit_SetEditString(Pedalboard_ActivePreset->name, PEDALBOARD_PRESET_MAX_NAME_LENGTH);
    #endif

    const bool *keymap = SDL_GetKeyboardState(NULL);

    InputData_Raw rawInput = {};
    rawInput.algPedalValue = 3000;

    while (run)
    {
        auto timestamp_frameStart = std::chrono::system_clock::now();

        SDL_PollEvent(&ev);

        #define TEST_FONT 0
        #if TEST_FONT
        // ST7920_Seek(91, 44);
        // ST7920_DrawChar('Z');
        // ST7920_CursorX += 9;
        // ST7920_DrawChar('x');

        ST7920_DrawStringCenteredInRect(S"XString\ntest\n12345 . . ", 0, 0, 128, 64, true, true);
        ST7920_BackToFront();
        #else
        GFX_Draw();
        #endif

        EMU_UpdateLCD(ST7920_FrontBuf, screenTexture);

        // input code
        InputData_Data.rotaryDir = INPUT_DIR_NULL;

        switch (ev.type)
        {
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            case SDL_EVENT_QUIT:
            {
                run = false;
                break;
            }

            case SDL_EVENT_MOUSE_WHEEL:
            {
                InputData_Data.rotaryDir = ev.wheel.integer_y > 0 ? INPUT_DIR_R : INPUT_DIR_L;
                break;
            }

            default:
            {
                break;
            }
        }

        rawInput.rotaryBtn    = keymap[SDL_SCANCODE_SPACE];
        rawInput.btnNext      = keymap[SDL_SCANCODE_RIGHT];
        rawInput.btnPrev      = keymap[SDL_SCANCODE_LEFT];
        rawInput.btnHome      = keymap[SDL_SCANCODE_ESCAPE];
        rawInput.btnEditBoard = keymap[SDL_SCANCODE_TAB];
        rawInput.btnSave      = keymap[SDL_SCANCODE_LALT];

        int alg = rawInput.algPedalValue;
        if (keymap[SDL_SCANCODE_DOWN])
        {
            alg -= 16;
        }
        else if (keymap[SDL_SCANCODE_UP])
        {
            alg += 16;
        }

        alg = clamp(alg, 0, 4095);

        rawInput.algPedalValue = (u16) alg;

        Input_Handle(rawInput);

        // rendering code.
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, screenTexture, NULL, NULL);
        SDL_RenderPresent(renderer);

        while (true)
        {
            long long frameDurationUs = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now() - timestamp_frameStart).count();

            if (frameDurationUs >= TARGET_FRAMETIME_US)
            {
                break;
            }

            SDL_DelayNS(1'000 * 100);
        }

        fflush(stdout);
    }

    wavThread.join();

    SDL_DestroyTexture(screenTexture);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}


void EMU_UpdateLCD(uint8_t *spiFrame, SDL_Texture *texture)
{
    u32 *texBuf;
    int  pitch;
    SDL_LockTexture(texture, NULL, (void **) &texBuf, &pitch);

    int filled = 0;

    uint8_t *p = spiFrame;
    while (true)
    {
        if (filled >= LCD_HEIGHT * LCD_WIDTH)
        {
            break;
        }

        if (*p == 0xF8)
        {
            p++;
            u16 y = ((*p++) & 0x70);
            y |= (*p++ & 0x70) >> 4;

            p++;

            u16 x = ((*p++) & 0x70);
            x |= (*p++ & 0x70) >> 4;
        }

        if (*p == 0xFA)
        {
            p++;

            for (int i = 0; i < 16; i++)
            {
                auto x = *p++ | (*p++ >> 4);
                for (int j = 7; j >= 0; j--)
                {
                    *texBuf++ = x & 1 << j ? LCD_COLOR_FRONT : LCD_COLOR_BACK;
                }
            }

            filled += 128;
        }
    }

    SDL_UnlockTexture(texture);
}

static void EMU_WAVPlay()
{
    if (wavThread.joinable())
    {
        wavThread.join();
    }
    wavThread = std::thread(WAVStreamer_Start, "../audio/batcountry.wav");
}


static void EMU_PlotFFT(f32 *buf, int n)
{
    fftwf_complex *signal = fftwf_alloc_complex(n);
    fftwf_complex *result = fftwf_alloc_complex(n);

    // init before fill.
    fftwf_plan plan = fftwf_plan_dft_1d(n, signal, result,FFTW_FORWARD,FFTW_ESTIMATE);

    for (int i = 0; i < n; ++i)
    {
        signal[i][0] = buf[i];
        signal[i][1] = 0;
    }

    fftwf_execute(plan);

    std::vector<f32> x;
    std::vector<f32> y;

    int i0 = (int) (20.0F / (SAMPLE_RATE / (float) n));

    for (int i = i0; i < n / 2; ++i)
    {
        f32 a = result[i][0];
        f32 b = result[i][1];

        f32 mag   = sqrtf(a * a + b * b);
        f32 magDb = 20 * log10f(mag);

        f32 freq = i * (SAMPLE_RATE / (float) n);
        // f32 freq = i;

        x.push_back(freq);
        y.push_back(magDb);

        // x.push_back(i);
        // y.push_back(mag);
    }

    plt::grid(true);

    plt::xlabel("Hz");
    plt::ylabel("dB");

    plt::tight_layout();

    plt::semilogx(x, y, "b-");

    fftwf_destroy_plan(plan);
    fftwf_free(signal);
    fftwf_free(result);
}
