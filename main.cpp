#include <cstdint>
#include <iostream>
#include <chrono>
#include <cstring>
#include <fstream>





class chip8
{
private:
    /* data */
public:
    uint8_t memory[4096];
    uint8_t display[64][32] = {};
    uint8_t pc;
    uint16_t index;
    uint16_t stack[16];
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
    int running = 1;
    std::chrono::steady_clock::time_point lastTime;
    double timerAccumulator = 0.0;
    chip8(/* args */);

    void run() {
        while (running) {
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
            switch (opcode & 0xF000) {
                case 0x0000:
                    switch (opcode & 0x00FF) {
                        case 0x00E0:
                            std::memset(memory, 0, 4096);
                            break;
                        case 0x00EE:

                            break;
                    }
                case 0x1000:
                    pc = (opcode & 0x0FFF);
                    break;
                case 0x6000:
                    V[(opcode & 0x0F00) >> 8] = opcode & 0x00FF;
                    break;
                case 0x7000:
                    V[(opcode & 0x0F00) >> 8] += opcode & 0x00FF;
                    break;
                case 0xA000:
                    index = (opcode & 0x0FFF);
                    break;


            }

        }
    }

    ~chip8();
};

chip8::chip8(/* args */)
{
    lastTime = std::chrono::steady_clock::now();
}

chip8::~chip8()
{
}


int main(){
    chip8 mym;

    std::ifstream file("ibm.ch8");
    std::string line;
    while (std::getline(file, line)) {
        std::cout << line << std::endl;
    }
file.close();

    return 0;
}
