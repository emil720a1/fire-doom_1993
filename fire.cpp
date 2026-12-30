#include <iostream>
#include <thread>
#include <chrono>

const int W = 60;
const int H = 20;
const char *ramp = " .:-=+*$@";
int heat[H][W];

int main()
{
    std::srand(time(nullptr));

    for (int x = 0; x < W; x++)
    {
        heat[H - 1][x] = 8;
    }
    while (true)
    {
        std::string frame = "/033[H";
        for (int y = 0; y < H - 1; y++)
        {
            for (int x = 0; x < W; x++)
            {
                int nx = x + (rand() % 3 - 1);
                if (nx >= 0 && nx < W)
                {
                    heat[y][nx] = std::max(0, heat[y + 1][x] - rand() % 2);
                }
                frame += ramp[heat[y][x]];
            }
            frame += '\n';
        }
        std::cout << frame;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    return 0;
}