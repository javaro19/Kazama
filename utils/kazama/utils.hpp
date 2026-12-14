// Copyright (c) Mela
// SPDX-License-Identifier: MIT

#pragma once

#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <limits>
#include <random>
#include <cctype>
#include <cassert>
#include <ios>
#include <algorithm>
#include <cstdio>
#include <cstddef>
#include <stdexcept>
#include <string_view>
#include <ranges>
#include <print>
#include <cstdint>

#ifdef _WIN32
#include <windows.h>
#endif

namespace kazama {

    namespace detail {
        inline std::mt19937 gen(std::random_device{}());

        template <typename Pred>
        inline bool is_x(std::string_view s, Pred pred) {
            if (s.empty()) {
                return false;
            }

            for (const auto& c : s) {
                if (!pred(static_cast<unsigned char>(c))) return false;
            }

            return true;
        }
    }

    inline void console_clear() {
        std::fflush(stdout);
#ifdef _WIN32
        HANDLE h{ GetStdHandle(STD_OUTPUT_HANDLE) };
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (GetConsoleScreenBufferInfo(h, &info)) {
            DWORD chars_written{};
            DWORD size{ static_cast<DWORD>((info.srWindow.Right - info.srWindow.Left + 1) * (info.srWindow.Bottom - info.srWindow.Top + 1)) };
            COORD pos{ 0,0 };
            FillConsoleOutputCharacter(h, ' ', size, pos, &chars_written);
            FillConsoleOutputAttribute(h, info.wAttributes, size, pos, &chars_written);
            SetConsoleTextAttribute(h, info.wAttributes);
            SetConsoleCursorPosition(h, pos);
            return;
        }
#endif
        std::print("\033[0m\033[2J\033[H");
        std::fflush(stdout);
    }

    inline void wait_s(std::uint32_t s) {
        std::this_thread::sleep_for(std::chrono::seconds(s));
    }

    inline void wait_ms(std::uint32_t ms) {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    }

    inline void input_clear() {
        std::cin.clear();
        if (std::cin.peek() == EOF || std::cin.peek() == '\n') {
            std::cin.ignore();
        }
        else {
            std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        }
    }

    [[nodiscard]] inline std::int32_t irandom(std::int32_t x, std::int32_t y) {
        assert(x <= y);
        if (x > y) {
            throw std::invalid_argument("x is greater than y!");
        }

        std::uniform_int_distribution<std::int32_t> dist(x, y);
        return dist(detail::gen);
    }

    [[nodiscard]] inline double frandom(double x, double y) {
        assert(x <= y);
        if (x > y) {
            throw std::invalid_argument("x is greater than y!");
        }

        std::uniform_real_distribution<double> dist(x, y);
        return dist(detail::gen);
    }

    [[nodiscard]] inline std::string trim(std::string s) {
        auto not_space{ [](unsigned char c) { return !std::isspace(c); } };
        s.erase(s.begin(), std::ranges::find_if(s, not_space));
        auto last_non_space{ std::ranges::find_if(s | std::views::reverse, not_space) };
        s.erase(last_non_space.base(), s.end());

        return s;
    }

    inline void console_setup(std::string_view title) {
        std::string t{ trim(static_cast<std::string>(title)) };
        if (t.empty()) {
            throw std::invalid_argument("Title cannot be empty!");
        }

#ifdef _WIN32
        SetConsoleTitleW(std::wstring(t.begin(), t.end()).c_str());
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
#else
        std::print("\033]0;{}\007", t);
        std::fflush(stdout);
#endif
    }

    inline void to_lower(std::string& s) {
        for (auto& c : s) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }

    inline void to_upper(std::string& s) {
        for (auto& c : s) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
    }

    inline void get() {
        std::string dummy{};
        std::getline(std::cin, dummy);
    }

    [[nodiscard]] inline bool is_alpha(std::string_view s) { return detail::is_x(s, [](unsigned char c) { return std::isalpha(c); }); }
    [[nodiscard]] inline bool is_punct(std::string_view s) { return detail::is_x(s, [](unsigned char c) { return std::ispunct(c); }); }
    [[nodiscard]] inline bool is_digit(std::string_view s) { return detail::is_x(s, [](unsigned char c) { return std::isdigit(c); }); }
    [[nodiscard]] inline bool is_lower(std::string_view s) { return detail::is_x(s, [](unsigned char c) { return std::islower(c); }); }
    [[nodiscard]] inline bool is_upper(std::string_view s) { return detail::is_x(s, [](unsigned char c) { return std::isupper(c); }); }
    [[nodiscard]] inline bool is_space(std::string_view s) { return detail::is_x(s, [](unsigned char c) { return std::isspace(c); }); }
    [[nodiscard]] inline bool is_alnum(std::string_view s) { return detail::is_x(s, [](unsigned char c) { return std::isalnum(c); }); }

    [[nodiscard]] inline std::string prompt(std::string_view question) {
        std::string answer{};
        std::print("{}", question);
        std::getline(std::cin, answer);
        return trim(answer);
    }

    [[nodiscard]] inline std::size_t count_chars(std::string_view s) {
        std::size_t chars{ 0 };

        for (const unsigned char c : s) {
            if ((c & 0xC0) != 0x80) ++chars;
        }

        return chars;
    }
}