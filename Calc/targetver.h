#pragma once

/**
 * If you want to set version of OS supported by HE_GUI_FRAMEWORK manually
 * please do this in this file before including sdkddkver.h otherwise the
 * resource compiler will not see the correct version.
 */

// #define _WIN32_WINNT _WIN32_WINNT_WIN7
// _WIN32_WINNT_WINTHRESHOLD NTDDI_WINTHRESHOLD
// #define NTDDI_VERSION NTDDI_WIN10_19H1

/**
 * Including sdkddkver.h defines the highest available Windows platform.
 */
#include <sdkddkver.h>
