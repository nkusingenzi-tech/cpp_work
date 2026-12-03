#include <windows.h>

#include <iostream>

int main() {
    const char* url = "https://www.youtube.com/watch?v=dQw4w9WgXcQ";

    std::cout << "Opening " << url << " 10 times...\n";

    for (int i = 0; i < 10; ++i) {
        HINSTANCE result = ShellExecuteA(
            nullptr,
            "open",
            url,
            nullptr,
            nullptr,
            SW_SHOWNORMAL
        );

        if (reinterpret_cast<intptr_t>(result) <= 32) {
            std::cerr << "Failed to open the URL on attempt " << i + 1 << '\n';
            return 1;
        }

        Sleep(250);
    }

    return 0;
}