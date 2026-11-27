#pragma once

#include <windows.h>

#include <functional>

namespace segah::setup {

// progress receives values in [0, 1].
using ProgressCallback = std::function<void(float)>;

// Runs the full install: payload copy, shortcuts, registry entries and the
// final app launch is left to the caller (main.cpp) so the splash can fade
// out first. Returns false on the first hard failure.
bool Install(HINSTANCE instance, const ProgressCallback& progress);

// Removes everything Install created, reporting progress in [0, 1].
// Intended to run from the copied uninstall.exe inside the install directory
// via "/uninstall". Self-deletes the running image before returning.
void Uninstall(const ProgressCallback& progress);

}  // namespace segah::setup
