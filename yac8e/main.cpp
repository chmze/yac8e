#include <iostream>
#include <fstream>
#include <limits>
#include <vector>

#include <SDL3/SDL.h>

#include "sprite.h"

static void read_rom_to(const char* fileName, std::vector<uint8_t>& mem, std::size_t offset)
{
    std::ifstream romFile(fileName, std::ios::binary);
    if (!romFile)
    {
        std::cerr << "Failed to open: " << fileName << "\n";
        return;
    }

    romFile.unsetf(std::ios::skipws);

    std::istream_iterator<uint8_t> start(romFile), end;
    std::copy(start, end, mem.begin() + offset);
}

static std::size_t extract_vx_index(uint16_t opcode)
{
    return (opcode & 0x0F00) >> 8;
}

static std::size_t extract_vy_index(uint16_t opcode)
{
    return (opcode & 0x00F0) >> 4;
}

static bool parse_sdl_keycode(SDL_Keycode keycode, uint8_t* const out)
{
    switch (keycode)
    {
    case SDLK_0:
        *out = 0; return true;
    case SDLK_1:
        *out = 1; return true;
    case SDLK_2:
        *out = 2; return true;
    case SDLK_3:
        *out = 3; return true;
    case SDLK_4:
        *out = 4; return true;
    case SDLK_5:
        *out = 5; return true;
    case SDLK_6:
        *out = 6; return true;
    case SDLK_7:
        *out = 7; return true;
    case SDLK_8:
        *out = 8; return true;
    case SDLK_9:
        *out = 9; return true;
    case SDLK_A:
        *out = 0xA; return true;
    case SDLK_B:
        *out = 0xB; return true;
    case SDLK_C:
        *out = 0xC; return true;
    case SDLK_D:
        *out = 0xD; return true;
    case SDLK_E:
        *out = 0xE; return true;
    case SDLK_F:
        *out = 0xF; return true;
    }

    return false;
}

static void update_sdl_texture(SDL_Texture* texture, const bool* display, uint32_t* pixels, uint32_t onColor, uint32_t offColor, std::size_t count)
{
    for (std::size_t i = 0; i < count; i++)
        pixels[i] = display[i] ? onColor : offColor;

    SDL_UpdateTexture(texture, nullptr, pixels, 64 * sizeof(uint32_t));
}

int main(int argc, char* argv[])
{
    const char* filename = "rom.ch8";

    if (argc > 1)
    {
        if (strcmp(argv[1], "-f") != 0 || argc == 2)
        {
            std::cerr << "Usage: yac8e [-f] <filename>\n";
            return 1;
        }
        filename = argv[2];
    }

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return 1;
    }

    std::vector<uint8_t> mem(4096, 0);
    read_rom_to(filename, mem, 0x200);

    const uint8_t width = 64;
    const uint8_t height = 32;
    const uint8_t scaling = 8;

    const uint32_t onPixelColor = 0xFFFFFFFF;
    const uint32_t offPixelColor = 0x00000000;

    const uint16_t digitSpriteOffset = 0x0;

    bool display[width * height] = { 0 };

    uint8_t vx[16] = { 0 };
    uint16_t i = 0;

    uint8_t delay = 0, sound = 0;

    uint16_t stack[16] = { 0 };
    uint8_t sp = 0;
    uint16_t pc = 0x200;

    bool keys[16] = { false };
    uint8_t keyPressFlag = 0;

    load_digits_to(mem, digitSpriteOffset);

    auto* window = SDL_CreateWindow("CHIP-8", width * scaling, height * scaling, 0);
    if (!window)
    {
        SDL_Log("Couldn't initialize SDL window: %s", SDL_GetError());
        return 1;
    }

    auto* renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer)
    {
        SDL_Log("Couldn't initialize SDL renderer: %s", SDL_GetError());
        return 1;
    }

    SDL_SetRenderLogicalPresentation(renderer, width, height, SDL_LOGICAL_PRESENTATION_DISABLED);

    auto* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, width, height);
    uint32_t texturePixels[width * height] = { 0 };
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

    auto lastTime = SDL_GetTicks();
    uint64_t elapsedDelayMs = 0, elapsedSoundMs = 0;

    std::srand(std::time(NULL));

    bool running = true;
    while (pc < 4096 && running)
    {
        SDL_Event event;
        SDL_PollEvent(&event);

        switch (event.type)
        {
        case SDL_EVENT_KEY_DOWN:
        {
            uint8_t keyIndex = 0;
            if (parse_sdl_keycode(event.key.key, &keyIndex))
            {
                keys[keyIndex] = true;
                if (keyPressFlag)
                {
                    vx[keyPressFlag & 0x0F] = keyIndex;
                    keyPressFlag = 0;
                }
            }
            break;
        }
        case SDL_EVENT_KEY_UP:
        {
            uint8_t keyIndex = 0;
            if (parse_sdl_keycode(event.key.key, &keyIndex))
                keys[keyIndex] = false;
            break;
        }
        case SDL_EVENT_QUIT:
            running = false;
            break;
        default:
            break;
        }

        if (keyPressFlag)
            continue;

        uint16_t opcode = mem[pc] << 8 | mem[pc + 1];
        std::cout << std::hex << opcode << "\n";

        bool jumped = false;
        int defaultedCount = 0;

        switch (opcode & 0xF000)
        {
        case 0x0000: // SYS addr
            break; // ignore
        case 0x1000: // JP addr
            pc = opcode & 0x0FFF;
            jumped = true;
            break;
        case 0x2000: // CALL addr
            stack[sp++] = pc;
            pc = opcode & 0x0FFF;
            jumped = true;
            break;
        case 0x3000: // SE Vx, byte
        {
            auto reg = extract_vx_index(opcode);
            auto byte = opcode & 0x00FF;
            if (vx[reg] == byte)
            {
                pc += 4;
                jumped = true;
            }
            break;
        }
        case 0x4000: // SNE Vx, byte
        {
            auto reg = extract_vx_index(opcode);
            auto byte = opcode & 0x00FF;
            if (vx[reg] != byte)
            {
                pc += 4;
                jumped = true;
            }
            break;
        }
        case 0x6000: // LD Vx, byte
        {
            auto reg = extract_vx_index(opcode);
            vx[reg] = opcode & 0x00FF;
            break;
        }
        case 0x7000: // ADD Vx, byte
        {
            auto reg = extract_vx_index(opcode);
            vx[reg] += opcode & 0x00FF;
            break;
        }
        case 0xA000: // LD I, addr
            i = opcode & 0x0FFF;
            break;
        case 0xC000: // RND Vx, byte
        {
            auto reg = extract_vx_index(opcode);
            auto byte = opcode & 0x00FF;
            uint8_t randByte = std::rand() % 0xFF;
            vx[reg] = randByte & byte;
            break;
        }
        case 0xD000: // DRW Vx, Vy, n
        {
            auto regX = extract_vx_index(opcode); auto regY = extract_vy_index(opcode);
            auto n = opcode & 0x000F;

            vx[0xF] = 0;

            for (uint8_t y = 0; y < n; y++)
            {
                auto line = mem[i + y];
                for (uint8_t x = 0; x < 8; x++)
                {
                    bool sprPixel = (line & (0x80 >> x)) > 0;
                    auto sprX = (vx[regX] + x) % width; auto sprY = (vx[regY] + y) % height;
                    auto sprIndex = sprY * width + sprX;

                    auto temp = display[sprIndex];
                    display[sprIndex] ^= sprPixel;

                    vx[0xF] |= 0x01 & (temp > display[sprIndex]);
                }
            }

            update_sdl_texture(texture, display, texturePixels, onPixelColor, offPixelColor, width * height);
            break;
        }
        default:
            defaultedCount++;
            break;
        }

        switch (opcode & 0xF00F)
        {
        case 0x8000: // LD Vx, Vy
        {
            auto regX = extract_vx_index(opcode); auto regY = extract_vy_index(opcode);
            vx[regX] = vx[regY];
            break;
        }
        case 0x8002: // AND Vx, Vy
        {
            auto regX = extract_vx_index(opcode); auto regY = extract_vy_index(opcode);
            vx[regX] &= vx[regY];
            break;
        }
        case 0x8003: // XOR Vx, Vy
        {
            auto regX = extract_vx_index(opcode); auto regY = extract_vy_index(opcode);
            vx[regX] ^= vx[regY];
            break;
        }
        case 0x8004: // ADD Vx, Vy
        {
            auto regX = extract_vx_index(opcode); auto regY = extract_vy_index(opcode);
            vx[0xF] = 0x01 & (std::numeric_limits<uint8_t>::max() - vx[regX] < vx[regY]);
            vx[regX] += vx[regY];
            break;
        }
        case 0x8005: // SUB Vx, Vy
        {
            auto regX = extract_vx_index(opcode); auto regY = extract_vy_index(opcode);
            vx[0xF] = 0x01 & (vx[regX] > vx[regY]);
            vx[regX] -= vx[regY];
            break;
        }
        case 0x9000: // SNE Vx, Vy
        {
            auto regX = extract_vx_index(opcode); auto regY = extract_vy_index(opcode);
            if (vx[regX] != vx[regY])
            {
                pc += 4;
                jumped = true;
            }
            break;
        }
        default:
            defaultedCount++;
            break;
        }

        switch (opcode & 0xF0FF)
        {
        case 0xE09E: // SKP Vx
        {
            auto reg = extract_vx_index(opcode);
            if (keys[vx[reg]])
            {
                pc += 4;
                jumped = true;
            }
            break;
        }
        case 0xE0A1: // SKNP Vx
        {
            auto reg = extract_vx_index(opcode);
            if (!keys[vx[reg]])
            {
                pc += 4;
                jumped = true;
            }
            break;
        }
        case 0xF007: // LD Vx, DT
        {
            auto reg = extract_vx_index(opcode);
            vx[reg] = delay;
            break;
        }
        case 0xF00A: // LD Vx, K
        {
            keyPressFlag = 0xF0 | extract_vx_index(opcode);
            break;
        }
        case 0xF015: // LD DT, Vx
        {
            auto reg = extract_vx_index(opcode);
            delay = vx[reg];
            break;
        }
        case 0xF018: // LD ST, Vx
        {
            auto reg = extract_vx_index(opcode);
            sound = vx[reg];
            break;
        }
        case 0xF01E: // ADD I, Vx
        {
            auto reg = extract_vx_index(opcode);
            i += vx[reg];
            break;
        }
        case 0xF029: // LD F, Vx
        {
            auto reg = extract_vx_index(opcode);
            i = digitSpriteOffset + vx[reg] * 5;
            break;
        }
        case 0xF033: // LD B, Vx
        {
            auto reg = extract_vx_index(opcode);
            mem[i] = vx[reg] / 100;
            mem[i + 1] = (vx[reg] / 10) % 10;
            mem[i + 2] = vx[reg] % 10;
            break;
        }
        case 0xF055: // LD [I], Vx
        {
            auto reg = extract_vx_index(opcode);
            for (uint8_t x = 0; x <= reg; x++)
                mem[i + x] = vx[x];
            break;
        }
        case 0xF065: // LD Vx, [I]
        {
            auto reg = extract_vx_index(opcode);
            for (uint8_t x = 0; x <= reg; x++)
                vx[x] = mem[i + x];
            break;
        }
        default:
            defaultedCount++;
            break;
        }

        switch (opcode)
        {
        case 0x00EE: // RET
            pc = stack[--sp] + 2;
            jumped = true;
            break;
        default:
            defaultedCount++;
            break;
        }

        if (opcode == 0)
            running = false;
        if (defaultedCount == 4 && opcode != 0)
            std::cout << "Unknown opcode! " << opcode << "\n";

        if (!jumped)
            pc += 2;

        auto now = SDL_GetTicks();
        elapsedDelayMs += now - lastTime;
        elapsedSoundMs += now - lastTime;
        lastTime = now;

        const int ms = 16;
        if (elapsedDelayMs > ms)
        {
            delay = (delay > 0) ? delay - 1 : 0;
            elapsedDelayMs = 0;
        }
        if (elapsedSoundMs > ms)
        {
            sound = (sound > 0) ? sound - 1 : 0;
            elapsedSoundMs -= ms;
        }

        SDL_RenderClear(renderer);

        SDL_FRect destRect = { 0, 0, width * scaling, height * scaling };
        SDL_RenderTexture(renderer, texture, nullptr, &destRect);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

