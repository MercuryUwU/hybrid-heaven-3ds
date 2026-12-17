// 3DS stand-in for the desktop's hh/callbacks.h: what si_pak.cpp and
// sections.cpp need from it.
#pragma once
#include <cstddef>
namespace hh {
void set_pak_rumble(int port, bool on);
void register_sections();
void register_runtime_functions();
size_t code_section_count();
}
