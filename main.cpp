#include <cstdint>
#include <iostream>
#include <chrono>
#include <cstring>
#include <fstream>
#include <random>

#include <raylib.h>

class chip8
{
private:
    /* data */
public:
    uint8_t memory[4096];
    uint8_t display[64][32] = {};
    uint16_t pc;
    uint16_t index;
    uint16_t stack[16];
    uint8_t sp {0};
    uint8_t delay_timer;
    uint8_t sound_timer;
    uint8_t V[16];
    uint8_t font[80] {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };
    const int keymap[16] = {
        KEY_X, KEY_ONE, KEY_TWO, KEY_THREE,
        KEY_Q, KEY_W, KEY_E, KEY_A,
        KEY_S, KEY_D, KEY_Z, KEY_C,
        KEY_FOUR, KEY_R, KEY_F, KEY_V
    };
    int running = 1;
    std::chrono::steady_clock::time_point lastTime;
    double timerAccumulator = 0.0;
    chip8(/* args */);

    void fetch() {
        auto currentTime = std::chrono::steady_clock::now();
        double elapsed = std::chrono::duration<double>(currentTime - lastTime).count();
        lastTime = currentTime;
        timerAccumulator += elapsed;
        while (timerAccumulator >= 1.0 / 60.0) {
            if (delay_timer > 0)
                delay_timer--;
            if (sound_timer > 0)
                sound_timer--;
            timerAccumulator -= 1.0 / 60.0;
            std::cout << delay_timer << sound_timer << std::endl;
        }

        // Fetch
        auto a = memory[pc];
        auto b = memory[pc + 1];
        auto opcode = (a*256)+b;
        pc += 2;
        static int count = 0;
        if (count++ < 25) printf("pc=%03X op=%04X\n", pc, opcode);
        switch (opcode & 0xF000) {
            case 0x0000:
                switch (opcode & 0x00FF) {
                    case 0x00E0:
                        std::memset(display, 0, sizeof(display));
                        break;
                    case 0x00EE:
                        sp--;
                        pc = stack[sp];
                        break;
                }
                break;
            case 0x1000:
                pc = (opcode & 0x0FFF);
                break;
            case 0x2000:
                stack[sp] = pc;
                sp++;
                pc = (opcode & 0x0FFF);
                break;
            case 0x3000: {
                int x {opcode & 0x0F00};
                int kk {opcode & 0x00FF};
                if (V[x >> 8] == kk) {
                    pc += 2;
                }
                break;
            }
            case 0x4000: {
                int x {(opcode & 0x0F00)>>8};
                int kk {opcode & 0x00FF};
                if (V[x] != kk) {
                    pc += 2;
                }
                break;
            }
            case 0x5000: {
                int x {(opcode & 0x0F00)>>8};
                int y {(opcode & 0x00F0)>>4};
                if (V[x] == V[y]) {
                    pc += 2;
                }
                break;
            }
            case 0x6000:
                V[(opcode & 0x0F00) >> 8] = opcode & 0x00FF;
                break;
            case 0x7000:
                V[(opcode & 0x0F00) >> 8] += opcode & 0x00FF;
                break;
            case 0x8000: {
                int last = opcode & 0x000F;
                int x {(opcode & 0x0F00)>>8};
                int y {(opcode & 0x00F0) >> 4};
                if ((opcode & 0x000F) == 0x6 || (opcode & 0x000F) == 0xE)
                    printf("8XY%X x=%d  V[x] before=%d\n", opcode & 0xF, x, V[x]);
                switch (last) {
                    case 0: {
                        V[x] = V[y];
                        break;
                    }
                    case 1:
                        V[x] = V[x] | V[y];
                        break;
                    case 2:
                        V[x] = V[x] & V[y];
                        break;
                    case 3:
                        V[x] = V[x] ^ V[y];
                        break;
                    case 4: {
                        int sum = V[x] + V[y];
                        V[x] = sum & 0xFF;
                        V[0xF] = (sum > 255) ? 1 : 0;
                        break;
                    }
                    case 5: {
                        V[0xF] = (V[x] > V[y]) ? 1 : 0;
                        int sub = V[x] - V[y];
                        V[x] = sub & 0xFF;
                        break;
                    }
                    case 6: {
                        if (V[x] & 1) {
                            V[0xF] = 1;
                        }else {
                            V[0xF] = 0;
                        }
                        V[x] = V[x] >> 1;
                        break;
                    }
                    case 7: {
                        V[0xF] = (V[y] > V[x]) ? 1 : 0;
                        int sub = V[y] - V[x];
                        V[x] = sub & 0xFF;
                        break;
                    }
                    case 0xE: {
                        if (V[x] & 0x1000) {
                            V[0xF] = 1;
                        }else {
                            V[0xF] = 0;
                        }
                        V[x] = V[x] << 1;


                        break;
                    }
                }
                break;
            }
            case 0x9000: {
                int x {opcode & 0x0F00};
                int y {opcode & 0x00F0};
                if (V[x>>8] != V[y >> 8]) {
                    pc += 2;
                }
                break;
            }
            case 0xA000:
                index = (opcode & 0x0FFF);
                break;
            case 0xB000:
                pc = (opcode & 0x0FFF) + V[0];
                break;
            case 0xC000: {
                int x {opcode & 0x0F00};
                int kk {opcode & 0x00FF};
                std::random_device rd;
                std::mt19937 g(rd());
                std::uniform_int_distribution<int> dist(0, 255);
                uint8_t r {static_cast<uint8_t>(dist(g))};
                V[x >> 8] = r & kk;
                break;
            }
            case 0xD000: {
                int x {V[(opcode & 0x0F00)>>8] % 64};
                int y {V[(opcode & 0x00F0 ) >> 4] % 32};
                int n = (opcode & 0x000F);//rows of sprite
                printf("D op=%04X x=%d y=%d n=%d index=%03X V0=%02X V1=%02X\n",
       opcode, x, y, n, index, V[0], V[1]);
                V[0xF] = 0;
                for (int z = 0; z < n && z + n < 64; z++) {
                    uint8_t sprite = memory[index+z];
                    for (int p = 0; p < 8 && y+z < 32 ; p++) {
                        if (sprite & (0x80>>p)) {
                            if (display[x+p][y+z]){V[0xF] = 1;}
                            display[x+p][y+z] ^=1 ;
                        }
                    }
                }
                break;
            }
            case 0xE000: {
                if ((opcode & 0x000F) == 0x000E) {
                    // SKP VX
                    int x {opcode & 0x0F00};
                    if (IsKeyDown(x)) {
                        pc += 2;
                    }
                }
                if ((opcode & 0x000F) == 0x0001) {
                    // SKNP VX
                    int x {opcode & 0x0F00};
                    if (!IsKeyDown(x)) {
                        pc += 2;
                    }
                }
                break;
            }

            case 0xF000: {
                int x = (opcode & 0x0F00) >> 8;
                switch (opcode & 0x00FF) {
                    case 0x0007: {
                        V[x] = delay_timer;
                        break;
                    }
                        case 0x000A: {
                            bool pressed = false;
                            for (int k=0; k < 16; k++) {
                                if (IsKeyDown(keymap[k])) {
                                    V[x] = k;
                                    pressed = true;
                                    break;
                            }
                        }
                            if (!pressed) pc -= 2;
                            break;
                    }
                    case 0x0015: {
                        delay_timer = V[x];
                        break;

                    }
                    case 0x0018: {
                        sound_timer = V[x];
                        break;

                    }
                    case 0x001E: {
                        index += V[x];
                        break;
                    }
                    //logic
                    case 0x0029: {
                        index = 0x50 + (V[x] & 0xF) * 5;
                        break;
                    }
                    case 0x0033: {
                        memory[index] = V[x]/100;
                        memory[index+1] = (V[x]/10)%10;
                        memory[index+2] = V[x]%10;
                        break;
                    }
                    case 0x0055: {
                        for (int n = 0; n <= x; n ++) {
                            memory[index + n] = V[n];
                        }
                        break;
                    }
                    case 0x0065: {
                        for (int n = 0; n <= x; n ++) {
                            V[n] = memory[index + n];
                        }
                        break;
                    }
                }
                break;
            }
        }
    }
    void dump() {
        for (int y = 0; y < 32; y++) {
            for (int x = 0; x < 64; x++)
                std::cout << (display[x][y] ? '#' : '.');
            std::cout << '\n';
        }
    }

    void run() {


        while (!WindowShouldClose())
        {
            BeginDrawing();
            ClearBackground(BLACK);

            for (int i = 0; i < 10; i++) fetch();
            if (IsKeyPressed(KEY_SPACE)) dump();
            for (int x = 0; x < 64; x++)
                for (int y = 0; y < 32; y++)
                    if (display[x][y])
                        DrawRectangle(x * 10, y * 10, 10, 10, WHITE);

            EndDrawing();
        }


    }

    ~chip8();
};

chip8::chip8(/* args */)
{
    lastTime = std::chrono::steady_clock::now();
    std::memset(memory, 0, sizeof(memory));
    std::memset(V, 0, sizeof(V));
    std::memcpy(memory + 0x50, font, sizeof(font));
    pc = 0x200;
}

chip8::~chip8()
{
}


int main(){
    chip8 mym;

    InitWindow(1000, 900, "Chip 8");

    std::ifstream file("E:\\Games\\Keypad Test [Hap, 2006].ch8", std::ios::binary);
    if (!file) {std::cout << "Error opening file" << std::endl; return 1;}
    file.read(reinterpret_cast<char*>(mym.memory + 0x200), 4096-0x200);
    std::cout << "loaded " << file.gcount() << " bytes\n";
    printf("%02X %02X %02X %02X\n",
       mym.memory[0x200], mym.memory[0x201],
       mym.memory[0x202], mym.memory[0x203]);
    SetTargetFPS(60);
    mym.run();
    CloseWindow();
    return 0;
}
