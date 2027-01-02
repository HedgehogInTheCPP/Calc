/*
 * Copyright 2009-present Elle Solomina, a.rainman on gmail point com
 */

#ifndef GUI_HPP
#define GUI_HPP

/**
 * gui.hpp : Contains wrapers and other usable helpers to work with GUI, process
 * user input, write program output, work with system database, etc.
 *
 * Uses HE_GUI_FRAMEWORK (this file + targetver.h on Win32) for Windows GUI
 * and... TODO: Qt Widgets or what Qt is best? for Linux and Android.
 */

static_assert(__cplusplus >= 202302L,
              "HE_GUI_FRAMEWORK is C++ latest-edge standard framework");

//---------------------------------------------------------------------------

#include <cstdint> // types
#ifdef _WIN32
#include <array>      // Layout
#include <functional> // for wide_char_to_multi_byte and multi_byte_to_wide_char
#include <optional>   // RegRead
#include <string>     // Edit, EditView
#else
// TODO: add Qt related headers here
#endif

namespace GUI {

#ifdef _WIN32

//---------------------------------------------------------------------------
#ifdef _DEBUG
#include <cassert> // assert
#define HE_GUI_FRAMEWORK_ASSUME(expr) assert(expr)
#else
#define HE_GUI_FRAMEWORK_ASSUME(expr) [[assume(expr)]]
#endif
//---------------------------------------------------------------------------
#ifdef _DEBUG
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>

/**
 * @brief Enable CRT debug leak detection in debug builds so leaking allocations
 *        are reported with call stacks at process exit. This mirrors the usual
 *        pattern of calling _CrtSetDbgFlag and _CrtSetReportMode early in
 *        startup.
 *
 * @warning Should be called before WinMain!
 */
void __cdecl setup_crt_leak_check() noexcept {
  // Report to output window and perform leak check at exit.
  auto flags = _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG);
  flags |= _CRTDBG_CHECK_ALWAYS_DF; // Turn on alloc and dealloc control
  flags |= _CRTDBG_ALLOC_MEM_DF;    // Turn on debug allocation
  flags |= _CRTDBG_LEAK_CHECK_DF;   // Perform leak check at program exit
  // Don't enable _CRTDBG_CHECK_CRT_DF here!
  _CrtSetDbgFlag(flags);
  // Ensure reports go to debugger output
  _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
  _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_DEBUG);
  _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_DEBUG);
}
#endif
//---------------------------------------------------------------------------

#ifdef NTDDI_VERSION
#error                                                                         \
    "Incorrect Windows SDK initialization. If you want to set version of OS supported by HE_GUI_FRAMEWORK please do this in targetver.h file before including sdkddkver.h otherwise the resource compiler will not see the correct version."
#endif

#include "targetver.h"

#ifndef NTDDI_VERSION
#error                                                                         \
    "Incorrect Windows SDK initialization. If you want to set version of OS supported by HE_GUI_FRAMEWORK please do this in targetver.h file before including sdkddkver.h otherwise the resource compiler will not see the correct version."
#endif

//---------------------------------------------------------------------------

/**
 * Check Windows version support for HE_GUI_FRAMEWORK GUI application. The
 * minimal supported version is Windows 2000, but some features are not
 * available in older versions.
 */

/**
 * HE_GUI_FRAMEWORK_DISABLE_IME removed because Unicode is used by Edit
 * and EditView.
 */

#if (NTDDI_VERSION < NTDDI_WIN2K)
#error                                                                         \
    "HE_GUI_FRAMEWORK framework is for the dialog based applications. Windows 2000 is the minimal possible version to compile."
#endif

#if (NTDDI_VERSION >= NTDDI_WINXP)
#define HE_GUI_FRAMEWORK_SUPPORT_LINK_WINDOW // LinkWindow, NMLINK
#else
#warning                                                                       \
    "The link in windows working from XP, before it's not working at all because system API isn't exist"
#endif

#if (NTDDI_VERSION >= NTDDI_WS03)
#define HE_GUI_FRAMEWORK_SUPPORT_SET_LIMIT_TEXT // EM_LIMITTEXT message
#else
#warning                                                                       \
    "From Windows XP 64 bit and Server 2003 you can use increased user input, before only 30000 symbols is possible."
#endif

#if (NTDDI_VERSION >= NTDDI_VISTA)
#define HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES       // SetProcessDPIAware
#define HE_GUI_FRAMEWORK_SUPPORT_AUTO_RESTART      // RegisterApplicationRestart
#define HE_GUI_FRAMEWORK_SUPPORT_DEVIRTUALIZED_REG // REG_OPTION_DONT_VIRTUALIZE
#else
#warning                                                                       \
    "Restart manager, DWM support and different DPI scaling supported from Vista and Server 2008."
#endif

#if (NTDDI_VERSION >= NTDDI_WIN10)
#define HE_GUI_FRAMEWORK_SUPPORT_DPI_FOR_WINDOW // GetDpiForWindow
/**
 * HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES_WITHOUT_RESTART removed because it's
 * very difficult to implement, and for Dialog applications it's completely
 * over-engineering and overhead: WM_DPICHANGED signal,
 * AdjustWindowRectExForDpi, SetProcessDpiAwarenessContext, WM_GETDPISCALEDSIZE
 * signal
 */
#endif

#if (NTDDI_VERSION >= NTDDI_WIN10)
/**
 * HE_GUI_FRAMEWORK_SUPPORT_WINDOWS_VERSION_CHECK removed because it's
 * overhead and the OS version checked only in compile time. Not fully
 * implemented.
 */
#else
#warning                                                                       \
    "Since Windows 10 and Server 2016 the HiDPI supported and Dialog based applications resized automatically when DPI changed."
#endif

#if (NTDDI_VERSION >= NTDDI_WIN10_RS5)
/**
 * Support extended styles for Edit control
 */
#define HE_GUI_FRAMEWORK_SUPPORT_EXTENDENT_STYLES
#else
#warning "Extended styles supported since Windows 10 RS5."
#endif

#if (NTDDI_VERSION >= NTDDI_WIN10_19H1)
/**
 * Support dark mode for Windows 10 1903+.
 */
#define HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
#else
#warning "Dark mode available since Windows 10 1903."
#endif

//---------------------------------------------------------------------------

#ifdef _DEBUG
/**
 * For testing only, not for production, this code needs to be moved to it's own
 * utility:
 */
// #define HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE_TEST_WIN32_HELPER_REALIZATION
#endif

//---------------------------------------------------------------------------

/// Explicitely enable C++ support by Windows SDK to use Unicode on systems
/// before Windows Vista or Server 2008
#define WINDOWS_ENABLE_CPLUSPLUS

/// Speed up build time by excluding rarely-used stuff from Windows headers
#define VC_EXTRALEAN
#define WIN32_LEAN_AND_MEAN

// #define NOAPISET // MultiByteToWideChar, WideCharToMultiByte
#define NODDEMLSPY
#define NO_COMMCTRL_DA
#define NOWINBASEINTERLOCK
#define NOIME
#define NORESOURCE
#define NODESKTOP
#define NOWINDOWSTATION
#define NOSECURITY
// #define NOMSG
#define NONCMESSAGES
#define NOMDI
#define NOSYSPARAMSINFO
#ifndef HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES
#define NOWINABLE
#endif
#define NO_STATE_FLAGS

#define NOGDICAPMASKS -CC_ *, LC_ *, PC_ *, CP_ *, TC_ *, RC_ *
#define NOVIRTUALKEYCODES -VK_ *
// #define NOWINMESSAGES -WM_ *, EM_ *, LB_ *, CB_ *
#define NOWINSTYLES -WS_ *, CS_ *, ES_ *, LBS_ *, SBS_ *, CBS_ *
#define NOSYSMETRICS -SM_ *
// #define NOMENUS -MF_ *
#define NOICONS -IDI_ *
#define NOKEYSTATES -MK_ *
#define NOSYSCOMMANDS -SC_ *
#define NORASTEROPS -Binary and Tertiary raster ops
// #define NOSHOWWINDOW -SW_ *
#define OEMRESOURCE -OEM Resource values
#define NOATOM -Atom Manager routines
#define NOCLIPBOARD -Clipboard routines
#ifndef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
#define NOCOLOR -Screen colors
#endif
//  #define NOCTLMGR -Control and Dialog routines
#define NODRAWTEXT -DrawText() and DT_ *
#if !defined(HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE) &&                            \
    !defined(HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES)
#define NOGDI -All GDI defines and routines
#endif
#define NOKERNEL -All KERNEL defines and routines
// #define NOUSER -All USER defines and routines
// #define NONLS -All NLS defines and routines
#define NOMB -MB_ *and MessageBox()
#define NOMEMMGR -GMEM_ *, LMEM_ *, GHND, LHND, associated routines
#define NOMETAFILE -typedef METAFILEPICT
#define NOMINMAX -Macros min(a, b) and max(a, b)
// #define NOMSG -typedef MSG and associated routines
#define NOOPENFILE -OpenFile(), OemToAnsi, AnsiToOem, and OF_ *
#define NOSCROLL -SB_ *and scrolling routines
#define NOSERVICE -All Service Controller routines, SERVICE_ equates, etc.
#define NOSOUND -Sound driver routines
#define NOTEXTMETRIC -typedef TEXTMETRIC and associated routines
#define NOWH -SetWindowsHook and WH_ *
// #define NOWINOFFSETS -GWL_ *, GCL_ *, associated routines
#define NOCOMM -COMM driver routines
#define NOKANJI -Kanji support stuff.
#define NOHELP -Help engine interface.
#define NOPROFILER -Profiler interface.
// #define NODEFERWINDOWPOS -DeferWindowPos routines
#define NOMCX -Modem Configuration Extensions

#define NOTOOLBAR Customizable bitmap - button toolbar control.
#define NOUPDOWN Up and Down arrow increment / decrement control.
#define NOSTATUSBAR Status bar control.
#define NOMENUHELP APIs to help manage menus, especially with a status bar.
#define NOTRACKBAR Customizable column - width tracking control.
#define NODRAGLIST APIs to make a listbox source and sink drag &drop actions.
#define NOPROGRESS Progress gas gauge.
#define NOHOTKEY HotKey control
#define NOHEADER Header bar control.
#ifndef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
#define NOIMAGEAPIS ImageList apis.
#endif
#define NOLISTVIEW ListView control.
#define NOTREEVIEW TreeView control.
#define NOTABCONTROL Tab control.
#define NOANIMATE Animate control.
#define NOBUTTON Button control.
#define NOSTATIC Static control.
#ifndef HE_GUI_FRAMEWORK_SUPPORT_EXTENDENT_STYLES
#define NOEDIT Edit control.
#endif
#define NOLISTBOX Listbox control.
#define NOCOMBOBOX Combobox control.
#define NOSCROLLBAR Scrollbar control.
#define NOTASKDIALOG Task Dialog.

#define NOMUI
#define NOTRACKMOUSEEVENT
#define NOFLATSBAPIS
#define NONATIVEFONTCTL
#define NOPAGESCROLLER
#define NOIPADDRESS
#define NODATETIMEPICK
#define NOMONTHCAL
#define NOUSEREXCONTROLS
#define NOTOOLTIPS
#define NOREBAR

//---------------------------------------------------------------------------
// clang-format off
/// Disable warnings for GUI code:
#pragma warning(disable : 4267) // 'argument': conversion from 'x' to 'y', possible loss of data
#pragma warning(disable : 4865) // the underlying type of 'x' will change when '/Zc:enumTypes' is specified on the command line
#pragma warning(disable : 5039) // 'x': pointer or reference to potentially throwing function passed to 'extern "C"' function under -EHc. Undefined behavior may occur if this function throws an exception.
// clang-format on
//---------------------------------------------------------------------------
#include <windows.h>
#ifdef HE_GUI_FRAMEWORK_SUPPORT_LINK_WINDOW
#include <commctrl.h>
#include <shellapi.h>
#endif
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
#include <dwmapi.h>
#include <uxtheme.h>
#endif

//---------------------------------------------------------------------------
/**
 * @brief Set application icons (small and big).
 *
 * @param main_window Handle to the application window.
 *
 * @param instance Handle to the application instance.
 *
 * @param small_icon_name Name of small icon resource.
 *
 * @param big_icon_name Name of big icon resource.
 *
 * @see MAKEINTRESOURCEW
 */
void set_application_icons(const HWND main_window, const HINSTANCE instance,
                           const PCWSTR small_icon_name,
                           const PCWSTR big_icon_name) noexcept {
  // clang-format off
  PostMessageW(main_window, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(LoadIconW(instance, small_icon_name)));
  PostMessageW(main_window, WM_SETICON, ICON_BIG,   reinterpret_cast<LPARAM>(LoadIconW(instance, big_icon_name)));
  // clang-format on
}

#ifdef HE_GUI_FRAMEWORK_SUPPORT_EXTENDENT_STYLES
/**
 * @brief Set window extended styles.
 *
 * @param window Handle to window.
 *
 * @param style The extended style(s) to set.
 */
void set_extended_style(const HWND window, const DWORD style) noexcept {
  PostMessageW(window, EM_SETEXTENDEDSTYLE, style, style);
}
#endif

#ifdef HE_GUI_FRAMEWORK_SUPPORT_LINK_WINDOW
/**
 * @brief Open link (url, file) in the default application.
 *
 * @param window the handle to the window.
 *
 * @param lParam the lParam parameter.
 *
 * @param id The ID of the link control.
 *
 * @return TRUE if the link was opened, FALSE otherwise.
 */
[[nodiscard]] auto open_link(const HWND window, const LPARAM lParam,
                             const UINT id) noexcept {
  const auto nm = reinterpret_cast<LPNMHDR>(lParam);
  if (nm->idFrom == id && nm->code == NM_CLICK) {
    const auto l = reinterpret_cast<PNMLINK>(lParam);
    ShellExecuteW(window, L"open", l->item.szUrl, nullptr, nullptr,
                  SW_SHOWNORMAL);
    return TRUE;
  } else {
    return FALSE;
  }
}
#endif

/**
 * @brief Set text to window. Should be zero terminated!
 *
 * @param window Handle to window.
 *
 * @param text Pointer to the ANSI text to set.
 *
 * @see Edit, SetWindowTextA
 */
void set_text(const HWND window, PCSTR const text) noexcept {
  SetWindowTextA(window, text);
}

/**
 * @brief Set text to window
 *
 * @param window Handle to window.
 *
 * @param text Pointer to the ANSI text to set.
 *
 * @param text_end Pointer to the end of the text (for C string terminator).
 *
 * @see Edit, SetWindowTextA
 */
void set_text(const HWND window, PSTR const text,
              PSTR const text_end) noexcept {
  *text_end = '\0'; // because of C string
  set_text(window, text);
}

/**
 * @brief Set text to window.
 *
 * @param window Handle to window.
 *
 * @param text Pointer to the ANSI text to set.
 *
 * @param size Size of the text in bytes.
 *
 * @see Edit, SetWindowTextA
 */
void set_text(const HWND window, PSTR const text, const UINT size) noexcept {
  set_text(window, text, text + size);
}

#ifdef HE_GUI_FRAMEWORK_SUPPORT_SET_LIMIT_TEXT
/**
 * @brief Set window text limit
 *
 * @param window Handle to window.
 *
 * @param limit Maximum number of characters the user can enter.
 *
 * @see Edit, PostMessageW
 */
void set_text_limit(const HWND window, const UINT limit) noexcept {
  PostMessageW(window, EM_SETLIMITTEXT, limit, 0);
}
#endif

/// @brief Goto end of text in window and scroll caret to it
void goto_end_of_text(const HWND window) noexcept {
  PostMessageW(window, EM_SETSEL, 0, -1);
  PostMessageW(window, EM_SCROLLCARET, 0, 0);
}

/**
 * @brief Callback implementation for std::wstring::resize_and_overwrite()
 *
 * @param code_page Code page to convert from.
 *
 * @param text Source multibyte text.
 *
 * @param length Source text length.
 *
 * @param buffer Destination UTF-16 buffer.
 *
 * @param size Destination buffer capacity.
 *
 * @see MultiByteToWideChar, std::wstring::resize_and_overwrite()
 */
[[nodiscard]] inline size_t
multi_byte_to_wide_char(UINT code_page, LPCCH __restrict text, UINT length,
                        LPWSTR __restrict buffer, size_t size) noexcept {
  HE_GUI_FRAMEWORK_ASSUME(
      length && length <= static_cast<UINT>(std::numeric_limits<int>::max()) &&
      size && size <= static_cast<size_t>(std::numeric_limits<int>::max()));

  return static_cast<size_t>(
      MultiByteToWideChar(code_page, 0, text, static_cast<int>(length), buffer,
                          static_cast<int>(size)));
}

/**
 * @brief Callback implementation for std::string::resize_and_overwrite()
 *
 * @param code_page Code page to convert to.
 *
 * @param text Source UTF-16 text.
 *
 * @param length Source text length.
 *
 * @param buffer Destination multibyte buffer.
 *
 * @param size Destination buffer capacity.
 *
 * @see WideCharToMultiByte, std::string::resize_and_overwrite()
 */
[[nodiscard]] size_t
wide_char_to_multi_byte(UINT code_page, LPCWCH __restrict text, UINT length,
                        LPSTR __restrict buffer, size_t size) noexcept {
  HE_GUI_FRAMEWORK_ASSUME(
      length && length <= static_cast<UINT>(std::numeric_limits<int>::max()) &&
      size && size <= static_cast<size_t>(std::numeric_limits<int>::max()));

  return static_cast<size_t>(
      WideCharToMultiByte(code_page, 0, text, static_cast<int>(length), buffer,
                          static_cast<int>(size), nullptr, nullptr));
}

/**
 * @brief GUI helper to use Edit control.
 *
 * @warning This can'be usable only after Edit called one time!
 * @warning This can'be usable only if Edit is multiline and for Dialog
 *          local edit option is enabled.
 *
 * @see Edit
 */
class EditView final {
public:
  /**
   * @brief Constructs an EditView object.
   *
   * @param edit Handle to a multiline edit control with the dialog-local edit
   *             option enabled.
   */
  explicit EditView(const HWND edit) noexcept
      // clang-format off
      : _handle(reinterpret_cast<HLOCAL>(SendMessageW(edit, EM_GETHANDLE, 0, 0))),
        _text(static_cast<PCWSTR>(LocalLock(_handle))),
        _length(static_cast<UINT>(SendMessageW(edit, WM_GETTEXTLENGTH, 0, 0))) {
    // clang-format on
    assert(_handle && _text);
  }

  ~EditView() noexcept { LocalUnlock(_handle); }

  EditView() = delete;
  EditView(EditView const &) = delete;
  EditView &operator=(EditView const &) = delete;
  EditView(EditView &&) = delete;

  /**
   * @return Length in UTF-16 units of the text.
   *
   * @see text()
   */
  [[nodiscard]] auto length() const noexcept { return _length; }

  /**
   * @return Pointer to the UTF-16 text.
   *
   * @see length()
   */
  [[nodiscard]] auto text() const noexcept { return _text; }

  /**
   * @brief Read text in the specified code page.
   *
   * @param code_page Code page to convert to.
   *
   * @param output Reference to the string to write the text to.
   *
   * @return text in the specified code page to the output parameter.
   *
   * @see WideCharToMultiByte, std::string::resize_and_overwrite()
   */
  void read(const UINT code_page, std::string &output) const noexcept {
    HE_GUI_FRAMEWORK_ASSUME(length() <= output.capacity());
    output.resize_and_overwrite(
        output.capacity(),
        std::bind_front(wide_char_to_multi_byte, code_page, text(), length()));
  }

  /**
   * @return Size in bytes of the data.
   *
   * @see data()
   */
  [[nodiscard]] auto size() const noexcept {
    return static_cast<UINT>(length() * sizeof(WCHAR));
  }

  /**
   * @return Pointer to the the data.
   *
   * @see size()
   */
  [[nodiscard]] auto data() const noexcept {
    return reinterpret_cast<const BYTE *const>(_text);
  }

private:
  [[no_unique_address]] const HLOCAL _handle;
  [[no_unique_address]] const WCHAR *const __restrict _text;
  [[no_unique_address]] const UINT _length;
};

/**
 * @brief GUI helper to use Edit control.
 *
 * @warning This relocate memory.
 * @warning This can'be usable only if Edit is multiline and for Dialog
 *          local edit option is enabled.
 *
 * @see EditView
 */
class Edit final {
public:
  /**
   * @brief Acquires and resizes the edit control's text buffer.
   *
   * @param edit Handle to a multiline edit control with the dialog-local edit
   *             option enabled.
   *
   * @param max_length Maximum text capacity in UTF-16 units.
   *
   * @note The control's local memory may be relocated. The buffer remains
   *       locked for this object's lifetime and is restored to the control
   *       when the object is destroyed.
   */
  explicit Edit(const HWND edit, const UINT max_length) noexcept
      : _edit(edit), _max_length(max_length) {
    assert(_max_length);
    _handle = reinterpret_cast<HLOCAL>(SendMessageW(_edit, EM_GETHANDLE, 0, 0));
    assert(_handle);
    _handle = LocalReAlloc(_handle, _max_length * sizeof(WCHAR), LMEM_MOVEABLE);
    assert(_handle);
    _text = static_cast<LPWSTR>(LocalLock(_handle));
    assert(_text);
  }

  ~Edit() noexcept {
    LocalUnlock(_handle);
    SendMessageW(_edit, EM_SETHANDLE, reinterpret_cast<WPARAM>(_handle), 0);
  }

  Edit() = delete;
  Edit(Edit const &) = delete;
  Edit &operator=(Edit const &) = delete;
  Edit(Edit &&) = delete;

  /**
   * @return Maximum size in bytes of the data.
   *
   * @see data()
   */
  [[nodiscard]] constexpr auto max_size() const noexcept {
    return _max_length * sizeof(WCHAR);
  }

  /**
   * @return Maximum length in UTF-16 units of the text.
   *
   * @see text()
   */
  [[nodiscard]] constexpr auto max_length() const noexcept {
    return _max_length;
  }

  /**
   * @brief Set end of the text.
   *
   * @see text(), length()
   */
  void set_text_end(PWSTR text_end) noexcept {
    HE_GUI_FRAMEWORK_ASSUME(text_end >= _text &&
                            UINT(text_end - _text) <= max_length());
    *text_end = L'\0'; // because of C string
  }

  /**
   * @brief Set length in UTF-16 units of the text.
   *
   * @see text(), max_length()
   */
  void set_length(const UINT length) noexcept {
    HE_GUI_FRAMEWORK_ASSUME(length <= max_length());
    set_text_end(_text + length);
  }

  /**
   * @return Pointer to the UTF-16 text.
   *
   * @see length()
   */
  [[nodiscard]] auto text() noexcept { return _text; }

  /**
   * @return Pointer to the the data.
   *
   * @see max_size()
   */
  [[nodiscard]] auto data() noexcept { return reinterpret_cast<PBYTE>(_text); }

  /**
   * @brief Set size in bytes of the data.
   *
   * @see data(), max_size()
   */
  void set_size(const UINT size) noexcept { set_length(size / sizeof(WCHAR)); }

  /**
   * @brief Write text in the specified code page.
   *
   * @param code_page Code page to convert from.
   *
   * @param text Pointer to the text to write.
   *
   * @param length Length of the text in bytes.
   *
   * @see MultiByteToWideChar
   */
  void write(const UINT code_page, PCSTR const text,
             const UINT length) noexcept {
    HE_GUI_FRAMEWORK_ASSUME(length <= max_length());
    set_length(
        MultiByteToWideChar(code_page, 0, text, length, _text, max_length()));
  }

  /**
   * @brief Write text in the specified code page.
   *
   * @param code_page Code page to convert from.
   *
   * @param text Text to write.
   */
  template <typename T>
  void write(const UINT code_page, const T &text) noexcept {
    write(code_page, text.data(), static_cast<UINT>(text.size()));
  }

  /**
   * @brief Write text in the specified code page.
   *
   * @param code_page Code page to convert from.
   *
   * @param text Pointer to the text to write.
   *
   * @param text_end Pointer to the end of the text.
   */
  void write(const UINT code_page, PCSTR const text,
             PCSTR const text_end) noexcept {
    write(code_page, text, static_cast<UINT>(text_end - text));
  }

private:
  [[no_unique_address]] const HWND _edit;
  [[no_unique_address]] HLOCAL _handle [[indeterminate]];
  [[no_unique_address]] LPWSTR __restrict _text [[indeterminate]];
  [[no_unique_address]] const UINT _max_length;
};

/**
 * @brief Helper to write data to system database.
 */
struct RegWrite final {
  explicit RegWrite(const HKEY root, PCWSTR subkey) noexcept {
    RegCreateKeyExW(root, subkey, FALSE, nullptr,
                    REG_OPTION_NON_VOLATILE
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DEVIRTUALIZED_REG
                        | REG_OPTION_DONT_VIRTUALIZE
#endif
                    ,
                    KEY_WRITE, nullptr, &key, nullptr);
  }

  ~RegWrite() noexcept { RegCloseKey(key); }

  RegWrite() = delete;
  RegWrite(const RegWrite &) = delete;
  RegWrite &operator=(RegWrite const &) = delete;
  RegWrite(RegWrite &&) = delete;

  void write(PCWSTR name, const DWORD value) const noexcept {
    RegSetValueExW(key, name, FALSE, REG_DWORD,
                   reinterpret_cast<const BYTE *>(&value), sizeof(value));
  }

  void write(PCWSTR name, const BYTE *data, const DWORD size) const noexcept {
    RegSetValueExW(key, name, FALSE, REG_BINARY, data, size);
  }

private:
  HKEY key;
};

/**
 * @brief Helper for read data from system database.
 */
struct RegRead final {
  explicit RegRead(const HKEY root, PCWSTR subkey) noexcept {
    RegOpenKeyExW(root, subkey, FALSE, KEY_READ, &key);
  }

  ~RegRead() noexcept { RegCloseKey(key); }

  RegRead() = delete;
  RegRead(const RegRead &) = delete;
  RegRead &operator=(RegRead const &) = delete;
  RegRead(RegRead &&) = delete;

  [[nodiscard]] std::optional<DWORD> read(PCWSTR name) const noexcept {
    DWORD type [[indeterminate]];
    DWORD out [[indeterminate]];
    DWORD outSize = sizeof(out);
    if (RegQueryValueExW(key, name, nullptr, &type,
                         reinterpret_cast<LPBYTE>(&out),
                         &outSize) == ERROR_SUCCESS) [[likely]] {
      if (type == REG_DWORD) [[likely]] {
        return out;
      }
    }
    return std::nullopt;
  }

  [[nodiscard]] UINT read(PCWSTR name, PBYTE out,
                          UINT out_size) const noexcept {
    DWORD type [[indeterminate]];
    if (RegQueryValueExW(key, name, nullptr, &type, out,
                         reinterpret_cast<LPDWORD>(&out_size)) == ERROR_SUCCESS)
        [[likely]] {
      if (type == REG_BINARY) [[likely]] {
        return out_size;
      }
    }
    return 0;
  }

private:
  HKEY key;
};

//---------------------------------------------------------------------------

#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
// clang-format off
/**
 * @brief Dynamic colors API for Windows 10 1903+.
 *
 * Uses the undocumented uxtheme exports:
 *   #104 RefreshImmersiveColorPolicyState
 *   #135 SetPreferredAppMode
 *   #136 FlushMenuThemes
 *
 * And define PreferredAppMode used by SetPreferredAppMode.
 *
 * The menu itself remains owned by system. No owner-draw, no WM_DRAWITEM,
 * and no custom menu colors are required.
 */
enum class PreferredAppMode : int {
  Default = 0,
  AllowDark = 1,
  ForceDark = 2,
  ForceLight = 3,
  Max = 4
};

using SetPreferredAppModeFn = PreferredAppMode(WINAPI *)(PreferredAppMode) noexcept;
static SetPreferredAppModeFn SetPreferredAppMode [[indeterminate]];

using RefreshImmersiveColorPolicyStateFn = void(WINAPI *)() noexcept;
static RefreshImmersiveColorPolicyStateFn RefreshImmersiveColorPolicyState [[indeterminate]];

using FlushMenuThemesFn = void(WINAPI *)() noexcept;
static FlushMenuThemesFn FlushMenuThemes [[indeterminate]];
// clang-format on

/**
 * @brief Init theming: get real adresses of uxtheme functions.
 *
 * @warning Should be called before WinMain!
 */
void init_uxtheme_callers() noexcept {
  auto uxtheme = GetModuleHandleW(L"uxtheme.dll");
  // clang-format off
#pragma warning(push)
#pragma warning(disable : 4191) // allow FARPROC -> function pointer casts here
  RefreshImmersiveColorPolicyState = reinterpret_cast<RefreshImmersiveColorPolicyStateFn>(
      GetProcAddress(uxtheme, MAKEINTRESOURCEA(104)));
  SetPreferredAppMode = reinterpret_cast<SetPreferredAppModeFn>(
      GetProcAddress(uxtheme, MAKEINTRESOURCEA(135)));
  FlushMenuThemes = reinterpret_cast<FlushMenuThemesFn>(
      GetProcAddress(uxtheme, MAKEINTRESOURCEA(136)));
#pragma warning(pop)
  // clang-format on
}

/**
 * @brief Application theme management.
 *
 * Provides a comprehensive theme management system for the calculator
 * application, supporting both light and dark modes. The theme system
 * automatically detects the user's Windows theme preference and applies
 * consistent styling to all UI elements, including the application window,
 * dialogs, menus, and interactive controls.
 *
 * Features:
 * - Automatic Windows theme detection (light/dark mode)
 * - Theme application to BUTTON, SCROLLBAR, COMBOBOX, LISTBOX, LISTVIEW,
 *   TREEVIEW, TAB, PROGRESSBAR, and TRACKBAR controls
 * - Customizable brushes for background and field colors
 * - Immersive dark mode support for title bars and application frames
 *
 * Usage:
 *   Theme theme;
 *   theme.init(application_main_window); // Initialize before any windows are
 *                                        // created
 *   theme.apply(some_window); // Apply theme to a window
 */
class Theme final {
  /// Dark window background
  static constexpr auto _dark_bakground_window_color = RGB(32, 32, 32);
  [[no_unique_address]] const HBRUSH _dark_bakground_window_brush =
      CreateSolidBrush(_dark_bakground_window_color);

  /// Slightly lighter gray than window for fields
  static constexpr auto _dark_bakground_field_color = RGB(45, 45, 45);
  [[no_unique_address]] const HBRUSH _dark_bakground_field_brush =
      CreateSolidBrush(_dark_bakground_field_color);

  /// Slightly darker text than pure light
  static constexpr auto _dark_bakground_text_color = RGB(240, 240, 240);

  /**
   * @brief Cached dark mode setting for the application.
   *
   * Stores whether dark mode is currently enabled. This value is determined
   * from the Windows Registry during initialization (in is_dark_mode with
   * is_main_window=true) and reused for performance to reduce registry reads.
   *
   * @note Marked with [[indeterminate]] to indicate the value is not
   *       initialized until is_dark_mode(true) is called during init().
   */
  [[no_unique_address]] bool _dark_mode [[indeterminate]];

  /**
   * @brief Checks whether dark mode is currently enabled.
   *
   * Returns the cached dark mode setting for the application.
   *
   * @return true if dark mode is enabled, false otherwise.
   *
   * @note This reflects the cached state; use is_dark_mode(is_main_window)
   *       to detect the current system preference.
   */
  [[nodiscard]] constexpr auto is_dark_mode() const noexcept {
    return _dark_mode;
  }

  /**
   * @brief Determines if dark mode should be used (system preference
   * detection).
   *
   * For the main application window, reads the Windows Registry to detect the
   * user's preferred application theme and caches the result in _dark_mode.
   * For other windows, this function is a no-op and returns the cached value.
   *
   * @param is_main_window If true, reads the Windows Personalize registry key
   *                       to detect the user's dark mode preference
   *                       (HKEY_CURRENT_USER\\Software\\Microsoft\\Windows\\
   *                       CurrentVersion\\Themes\\Personalize\\AppsUseLightTheme).
   *                       If false, uses the cached _dark_mode value.
   *
   * @return true if dark mode is enabled, false for light mode.
   *
   * @note Registry value: AppsUseLightTheme = 0 means dark mode is enabled,
   *       non-zero means light mode is enabled.
   *
   * @see init()
   */
  [[nodiscard]] auto is_dark_mode(const bool is_main_window) noexcept {
    if (is_main_window) {
      // clang-format off
      const RegRead personalize(HKEY_CURRENT_USER,
                  L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize");
      const auto light = personalize.read(L"AppsUseLightTheme");
      _dark_mode = light && *light == 0;
      // clang-format on
    }
    return is_dark_mode();
  }

  /**
   * @brief Applies theme styling to a window via SetWindowTheme.
   *
   * Callback function used with EnumChildWindows to recursively apply the
   * theme to all child windows. Sets the window theme based on whether dark
   * mode is enabled, using either "DarkMode_Explorer" or "Explorer" theme.
   *
   * @param window The HWND of the window to theme.
   *
   * @param dark The LPARAM indicating whether dark mode is enabled (non-zero
   *        for dark, zero for light).
   *
   * @return TRUE to continue enumeration of child windows.
   *
   * @note This is a static callback function for use with EnumChildWindows().
   */
  static auto CALLBACK theme(const HWND window, const LPARAM dark) noexcept {
    SetWindowTheme(window, dark ? L"DarkMode_Explorer" : L"Explorer", nullptr);
    return TRUE;
  }

public:
  /**
   * @brief Default constructor.
   *
   * Creates an uninitialized theme. Must first call init().
   */
  constexpr Theme() noexcept { /*no init here*/ };

  /**
   * @brief Initializes the application theme system.
   *
   * Must be called before any window is initialized. This function:
   * - Sets the application's preferred appearance mode to allow dark themes
   * - Applies the theme to the main application window
   *
   * @param application_main_window The HWND of the main application window.
   *
   * @warning Must be called during application initialization, before window
   *          creation.
   */
  void init(const HWND application_main_window) noexcept {
    SetPreferredAppMode(PreferredAppMode::AllowDark);
    apply(application_main_window, false, true);
  }

  Theme(Theme const &) = delete;
  Theme &operator=(Theme const &) = delete;
  Theme(Theme &&) = delete;

  /**
   * @brief Applies the theme to a window and all its child controls.
   *
   * Applies theme to application title bar, application frame, menus, and for
   * interactive controls that repaints itself based on its current state.
   * Supported controls: BUTTON, SCROLLBAR, COMBOBOX, LISTBOX, LISTVIEW,
   * TREEVIEW, TAB, PROGRESSBAR, TRACKBAR.
   *
   * @param window The HWND of the window to theme.
   *
   * @param redraw If true, redraws the window and all child windows after
   *               applying the theme. Default is false.
   *
   * @param is_main_window If true, detects the system's dark mode preference
   *                       from Windows Registry and applies it. Only set to
   *                       true for the main application window. Default is
   *                       false.
   *
   * @note Child windows are automatically enumerated and themed recursively.
   *
   * @see dialog_background(), static_control(), edit()
   */
  void apply(const HWND window, const bool redraw = false,
             const bool is_main_window = false) noexcept {
    theme(window, is_dark_mode(is_main_window));
    title_bar_and_frame(window);
    EnumChildWindows(window, theme, is_dark_mode());
    if (redraw) {
      RedrawWindow(window, nullptr, nullptr,
                   RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    }
    menus();
  }

  /**
   * @brief Gets the appropriate background brush for DIALOG controls.
   *
   * Returns the correct brush based on the current theme (light or dark mode).
   * In dark mode, returns a dark background brush; in light mode, returns the
   * system default window background brush.
   *
   * @return An INT_PTR representing the HBRUSH to use for dialog backgrounds.
   *
   * @note Use this in WM_CTLCOLORDLG message handling to properly theme
   *       dialogs.
   */
  [[nodiscard]] auto dialog_background() const noexcept {
    return reinterpret_cast<INT_PTR>(is_dark_mode()
                                         ? _dark_bakground_window_brush
                                         : GetSysColorBrush(COLOR_WINDOW));
  }

  /**
   * @brief Applies theme to STATIC control.
   *
   * Configures the text and background colors for static controls based on
   * the current theme. In dark mode, uses custom dark theme colors; in light
   * mode, uses system default colors.
   *
   * @param wPhdc The WPARAM value from WM_CTLCOLORSTATIC, which contains the
   *              device context handle (HBRUSH cast to WPARAM).
   *
   * @return An INT_PTR representing the HBRUSH to use for the control
   *         background.
   *
   * @note Use this in WM_CTLCOLORSTATIC message handling. The returned brush
   *       paints the static control background, while text and background
   *       colors are set on the provided device context.
   *
   * @see _dark_bakground_text_color, _dark_bakground_window_color
   */
  [[nodiscard]] auto static_control(const WPARAM wPhdc) const noexcept {
    auto hdc = reinterpret_cast<HDC>(wPhdc);
    SetTextColor(hdc, is_dark_mode() ? _dark_bakground_text_color
                                     : GetSysColor(COLOR_WINDOWTEXT));
    SetBkColor(hdc, is_dark_mode() ? _dark_bakground_window_color
                                   : GetSysColor(COLOR_WINDOW));
    return reinterpret_cast<INT_PTR>(is_dark_mode()
                                         ? _dark_bakground_window_brush
                                         : GetSysColorBrush(COLOR_WINDOW));
  }

  /**
   * @brief Applies theme to EDIT controls.
   *
   * Configures the text and background colors for edit controls based on
   * the current theme. In dark mode, uses custom dark theme colors for input
   * fields. In light mode, defers to default system behavior.
   *
   * @param wPhdc The WPARAM value from WM_CTLCOLOREDIT, which contains the
   *              device context handle (HBRUSH cast to WPARAM).
   *
   * @return An INT_PTR representing the HBRUSH to use for the control
   *         background, or FALSE to use default light mode behavior.
   *
   * @note Use this in WM_CTLCOLOREDIT message handling (e.g., for text input
   *       fields in the calculator display).
   *
   * @see _dark_bakground_text_color, _dark_bakground_field_color
   */
  [[nodiscard]] auto edit(const WPARAM wPhdc) const noexcept {
    if (is_dark_mode()) {
      auto hdc = reinterpret_cast<HDC>(wPhdc);
      SetTextColor(hdc, _dark_bakground_text_color);
      SetBkColor(hdc, _dark_bakground_field_color);
      return reinterpret_cast<INT_PTR>(_dark_bakground_field_brush);
    } else {
      // Fall back to default light behavior
      return reinterpret_cast<INT_PTR>(nullptr);
    }
  }

private:
  /**
   * @brief Applies dark mode theme to the application title bar and frame.
   *
   * Uses the Windows Desktop Window Manager (DWM) API to apply immersive dark
   * mode styling to the window's title bar and frame, creating a cohesive dark
   * theme appearance.
   *
   * @param window The HWND of the window to apply title bar theming to.
   *
   * @note This uses DwmSetWindowAttribute with DWMWA_USE_IMMERSIVE_DARK_MODE
   *       to enable Windows 10 1903+ native dark mode for window frames.
   */
  void title_bar_and_frame(const HWND window) const noexcept {
    auto value = is_dark_mode() ? TRUE : FALSE;
    DwmSetWindowAttribute(window, DWMWA_USE_IMMERSIVE_DARK_MODE, &value,
                          sizeof(value));
  }

  /**
   * @brief Refreshes and applies dark mode theme to menus.
   *
   * Updates the application's menu appearance to match the current theme by
   * refreshing the immersive color policy state and flushing menu themes.
   *
   * @note Typically called as part of the theme application process to ensure
   *       menus reflect the current dark/light mode setting.
   */
  static void menus() noexcept {
    RefreshImmersiveColorPolicyState();
    FlushMenuThemes();
  }
};
#endif

//---------------------------------------------------------------------------

/*
 * @brief Helper to work with points in Layout
 *
 * This struct represents a 2D point with x and y coordinates, inheriting from
 * the Windows API tagPOINT structure. It provides constructors for default
 * initialization and for specifying coordinates, allowing for easy manipulation
 * of point data in GUI layouts.
 */
struct Point final : tagPOINT {
  /// @brief Default constructor for Point.
  constexpr Point() noexcept { /*no init here*/ };

  /**
   * @brief Constructs a Point with specified x and y coordinates.
   *
   * @param x_ The x-coordinate of the point.
   *
   * @param y_ The y-coordinate of the point.
   */
  constexpr Point(const LONG x_, const LONG y_) noexcept {
    x = x_;
    y = y_;
  }
};

/**
 * @brief Helper to work with sizes in Layout
 *
 * This struct represents a 2D size with width and height coordinates,
 * inheriting from the Windows API tagSIZE structure. It provides constructors
 * for default initialization and for specifying dimensions, allowing for easy
 * manipulation of size data in GUI layouts.
 */
struct Size final : tagSIZE {
  /// @brief Default constructor for Size.
  constexpr Size() noexcept { /*no init here*/ };

  /**
   * @brief Constructs a Size with specified width and height.
   *
   * @param width The width of the size.
   *
   * @param height The height of the size.
   */
  constexpr Size(const LONG width, const LONG height) noexcept {
    cx = width;
    cy = height;
  }

  [[nodiscard]] constexpr auto width() const noexcept { return cx; }

  [[nodiscard]] constexpr auto height() const noexcept { return cy; }

  /**
   * @brief Converts the size to a point.
   *
   * @return A Point representing the size.
   */
  [[nodiscard]] constexpr operator Point() const noexcept {
    return {width(), height()};
  }
};

/**
 * @brief Helper to work with rectangles in Layout
 *
 * This struct represents a 2D rectangle with left, top, right, and bottom
 * coordinates, inheriting from the Windows API tagRECT structure. It provides
 * constructors for default initialization and for specifying dimensions,
 * allowing for easy manipulation of rectangle data in GUI layouts.
 */
struct Rect final : tagRECT {
  /// @brief Default constructor for Rect.
  constexpr Rect() noexcept { /*no init here*/ };

  /**
   * @brief Constructs a Rect with specified position and size.
   *
   * @param x The x-coordinate of the rectangle's top-left corner.
   *
   * @param y The y-coordinate of the rectangle's top-left corner.
   *
   * @param width The width of the rectangle.
   *
   * @param height The height of the rectangle.
   */
  constexpr Rect(const LONG x, const LONG y, const LONG width,
                 const LONG height) noexcept {
    left = x;
    top = y;
    right = x + width;
    bottom = y + height;
  }

  /**
   * @brief Constructs a Rect with specified top-left and bottom-right points.
   *
   * @param left_top The top-left corner of the rectangle.
   *
   * @param width The width of the rectangle.
   *
   * @param height The height of the rectangle.
   */
  constexpr Rect(const Point left_top, const LONG width,
                 const LONG height) noexcept {
    left = left_top.x;
    top = left_top.y;
    right = left_top.x + width;
    bottom = left_top.y + height;
  }

  /**
   * @brief Constructs a Rect with specified top-left and bottom-right points.
   *
   * @param left_top The top-left corner of the rectangle.
   *
   * @param right_bottom The bottom-right corner of the rectangle.
   */
  constexpr Rect(const Point left_top, const Point right_bottom) noexcept {
    left = left_top.x;
    top = left_top.y;
    right = right_bottom.x;
    bottom = right_bottom.y;
  }

  /**
   * @brief Constructs a Rect with a specified size and optional base shift.
   *
   * @param size The size of the rectangle.
   *
   * @param base_shift The shift applied to the rectangle's position.
   */
  constexpr Rect(const Size &size, const LONG base_shift = 0) noexcept {
    left = base_shift;
    top = base_shift;
    right = size.width() + base_shift;
    bottom = size.height() + base_shift;
  }

  Rect(const Rect &) = delete;
  Rect &operator=(Rect const &) = delete;

  [[nodiscard]] constexpr auto x() const noexcept { return left; }

  [[nodiscard]] constexpr auto y() const noexcept { return top; }

  [[nodiscard]] constexpr auto width() const noexcept { return right - left; }

  [[nodiscard]] constexpr auto height() const noexcept { return bottom - top; }

  /**
   * @brief Constructs a Rect with specified client point and window size.
   *
   * @param client_point The top-left corner of the rectangle in client
   *        coordinates.
   *
   * @param window The window rectangle in screen coordinates.
   *
   * @see GetWindowRect, ScreenToClient.
   */
  constexpr Rect(const Point client_point, const Rect &window) noexcept {
    left = client_point.x;
    top = client_point.y;
    right = client_point.x + window.width();
    bottom = client_point.y + window.height();
  }

  /**
   * @brief Converts the rectangle to a size.
   *
   * @return A Size representing the rectangle's dimensions.
   *
   * @pre that the rectangle's left and top coordinates are zero.
   *
   * @see GetClientRect, GetWindowRect.
   */
  [[nodiscard]] constexpr operator Size() const noexcept {
    HE_GUI_FRAMEWORK_ASSUME(!left && !top);
    return {right, bottom};
  }
};

/// @brief Helper for resize Layout
enum class Anchor : uint8_t {
  None = 0,
  HorizontalStretch = 1 << 0,
  Left = 1 << 1,
  Right = 1 << 2,
  VerticalStretch = 1 << 3,
  Top = 1 << 4,
  Bottom = 1 << 5
};

/// @brief Bitwise OR for Anchor
constexpr static auto operator|(Anchor lhs, Anchor rhs) noexcept {
  using T = std::underlying_type_t<Anchor>;
  return static_cast<Anchor>(static_cast<T>(lhs) | static_cast<T>(rhs));
}

/// @brief Bitwise AND for Anchor
constexpr static auto operator&(Anchor lhs, Anchor rhs) noexcept {
  using T = std::underlying_type_t<Anchor>;
  return static_cast<Anchor>(static_cast<T>(lhs) & static_cast<T>(rhs));
}

/// @brief Helper to check if a flag is set for Anchor
constexpr static auto has_flag(Anchor value, Anchor flag) noexcept {
  return static_cast<bool>(value & flag);
}

/**
 * @class Layout
 * @brief Template-based dynamic window layout manager with anchor-based
 *        resizing.
 *
 * @tparam elements Compile-time constant specifying the number of child
 *         controls managed by this layout. This determines the fixed size of
 *         all internal arrays (handles, widths, heights, margins, anchors).
 *
 * A sophisticated layout management system for Windows dialog-based
 * applications that automatically handles the repositioning and resizing of
 * child controls when the parent window is resized. The system uses an
 * anchor-based approach similar to WinForms and other UI frameworks, where each
 * control can specify how it should adapt to size changes.
 *
 * **Key Features:**
 * - **Anchor-based positioning**: Each control specifies anchor constraints
 *   that determine how it moves and resizes relative to window edges
 * - **Deferred window updates**: Uses Windows BeginDeferWindowPos /
 *   DeferWindowPos / EndDeferWindowPos for efficient batched window updates
 * - **Compile-time constexpr support**: All initialization methods are
 *   constexpr, allowing compile-time configuration when possible
 * - **Minimal memory overhead**: Uses [[no_unique_address]] to minimize memory
 *   footprint of layout constraints
 * - **Minimum size enforcement**: Supports minimum window dimensions to prevent
 *   controls from becoming too small
 *
 * **Anchor Behaviors:**
 * The Anchor enum flags control how a control responds to parent window
 * resizes:
 *   - **Left**: Control's left edge stays fixed distance from parent's left
 *               edge
 *   - **Right**: Control's right edge stays fixed distance from parent's right
 *                edge
 *   - **HorizontalStretch**: Control stretches/shrinks horizontally with the
 *                            window
 *   - **Top**: Control's top edge stays fixed distance from parent's top edge
 *   - **Bottom**: Control's bottom edge stays fixed distance from parent's
 *                 bottom edge
 *   - **VerticalStretch**: Control stretches/shrinks vertically with the window
 *   - **None**: Control does not resize or move with the window
 *
 * **Usage Example:**
 * ```cpp
// Create a layout for a dialog with 3 controls
Layout<3> layout;

// Initialize with the main dialog window
layout.init_window(dialog_hwnd);
layout.init_min_sizes(400, 300); // Minimum 400x300 pixels

// Register controls with their resize behavior
layout.init_anchor(dialog_hwnd, 0, IDC_EDIT_MAIN,
                   Anchor::Left | Anchor::Top | Anchor::HorizontalStretch);
layout.init_anchor(dialog_hwnd, 1, IDC_BTN_OK,
                   Anchor::Right | Anchor::Bottom);
layout.init_anchor(dialog_hwnd, 2, IDC_LIST_RESULTS,
                   Anchor::Left | Anchor::Top | Anchor::HorizontalStretch
                   | Anchor::VerticalStretch);

// Handle WM_SIZE in dialog procedure
case WM_SIZE:
    layout.resize(LOWORD(lParam), HIWORD(lParam));
    break;
 * ```
 *
 * @note Non-copyable and non-move-constructible for safety
 *
 * @note All initialization must occur before the first resize call
 *
 * @see Anchor, Constraints, Point, Rect
 */
template <typename uint8_t elements> class Layout {
public:
  /**
   * @brief Default constructor.
   *
   * Creates an uninitialized layout. Must first call init_window(),
   * init_min_sizes(), and multiple init_anchor() before using resize().
   */
  constexpr Layout() noexcept { /*no init here*/ };

  Layout(Layout const &) = delete;
  Layout &operator=(Layout const &) = delete;
  Layout(Layout &&) = delete;

protected:
  /**
   * @struct Constraints
   * @brief Stores sizing and positioning constraints for all managed controls.
   *
   * This nested structure maintains the complete set of constraints needed to
   * properly reposition and resize each child control. It uses fixed-size
   * arrays indexed by control index [0...elements).
   *
   * **Data Members:**
   * - handles: Array of HWND for each managed child control
   * - widths: Array of original widths for each control
   * - heights: Array of original heights for each control
   * - margins: Array of margin information (distance from edges) for each
   *            control
   * - anchors: Array of Anchor flags specifying resize behavior for each
   *            control
   *
   * @tparam elements Number of controls managed by the parent Layout
   */
  template <typename uint8_t elements> struct Constraints {
    /**
     * @brief Default constructor.
     *
     * Creates an uninitialized constraints. Must first call init() for each
     * layout element.
     */
    constexpr Constraints() noexcept { /*no init here*/ };

    /**
     * @brief Initializes constraints for a single control.
     *
     * Called by Layout::init_anchor() to capture the current size and position
     * of a control, along with its anchor settings. The margins are calculated
     * as the distance from each edge of the client area.
     *
     * **Calculation Details:**
     * - left margin = control's left position relative to client origin
     * - right margin = (layout width) - (control's right edge)
     * - top margin = control's top position relative to client origin
     * - bottom margin = (layout height) - (control's bottom edge)
     *
     * These margins form the basis for all future resize calculations.
     *
     * @param layout Pointer to the parent Layout instance (for querying
     *        dimensions)
     *
     * @param index Zero-based index in the constraints arrays [0, elements)
     *
     * @param handle The HWND of the child control being registered
     *
     * @param client Reference to Rect containing the control's current position
     *        and size in client coordinates relative to the parent
     *
     * @param anchor Anchor flags specifying how this control should resize
     *
     * @note This method should only be called by Layout::init_anchor()
     */
    void init(const Layout *layout, const uint8_t index, const HWND handle,
              const Rect &client, const Anchor anchor) noexcept {
      handles[index] = handle;

      margins[index].left = client.left;
      margins[index].right = layout->size().width() - client.right;

      margins[index].top = client.top;
      margins[index].bottom = layout->size().height() - client.bottom;

      widths[index] = client.width();
      heights[index] = client.height();

      anchors[index] = anchor;
    }

    Constraints(Constraints const &) = delete;
    Constraints &operator=(Constraints const &) = delete;
    Constraints(Constraints &&) = delete;

    // clang-format off
    /// @brief Window handles for all managed controls
    [[no_unique_address]] std::array<HWND, elements> handles [[indeterminate]];
    /// @brief Original widths of all controls
    [[no_unique_address]] std::array<LONG, elements> widths [[indeterminate]];
    /// @brief Original heights of all controls
    [[no_unique_address]] std::array<LONG, elements> heights [[indeterminate]];
    /// @brief Margin information (distances from edges) for all controls
    [[no_unique_address]] std::array<Rect, elements> margins [[indeterminate]];
    /// @brief Anchor flags specifying resize behavior for all controls
    [[no_unique_address]] std::array<Anchor, elements> anchors [[indeterminate]];
    // clang-format on
  };

public:
  /**
   * @brief Initializes the layout with the current window dimensions.
   *
   * Retrieves the client area rectangle of the specified window and stores its
   * dimensions. This establishes the baseline size against which future resize
   * operations are calculated. Should be called before registering any
   * controls.
   *
   * @param window The HWND of the parent window whose client area dimensions
   *        will be captured
   *
   * @post _width and _height contain the current client dimensions
   *
   * @note Call this before init_anchor() and resize()
   */
  void init_window(const HWND window) noexcept {
    Rect client [[indeterminate]];
    GetClientRect(window, &client);
    _size = client;
  }

  /**
   * @brief Sets the minimum allowable window dimensions.
   *
   * Specifies the smallest size to which the window can be resized. When
   * calculating new control positions during a resize operation, these minimums
   * can be used to prevent controls from becoming too small or overlapping.
   *
   * @param window The HWND of the parent dialog window
   *
   * @param client_min_size Minimum size in pixels (typically used in
   *                        WM_GETMINMAXINFO)
   *
   * @post _min_size is set for later reference
   *
   * @note These values are stored but not enforced by the Layout class;
   *       they are typically used by the dialog procedure for WM_GETMINMAXINFO
   */
  void init_min_sizes(const HWND window, const Size &min_size) noexcept {
    adjust_window_min_sizes(window, min_size);
    _min_size = min_size;
  }

  /**
   * @brief Registers a child control with its anchor constraints.
   *
   * Captures the current size and position of a dialog control and registers it
   * with the layout manager under the specified index. The control's position
   * and size are recorded relative to the parent window's client area, along
   * with its anchor settings that determine how it should resize.
   *
   * **Processing Steps:**
   * 1. Retrieves the control's HWND using GetDlgItem()
   * 2. Gets its screen coordinates via GetWindowRect()
   * 3. Converts screen coordinates to client coordinates of the parent
   * 4. Calls Constraints::init() to store margins and dimensions
   *
   * @param parent The HWND of the parent dialog window
   *
   * @param index Zero-based index for this control in the constraints arrays
   *        Must be < elements
   *
   * @param id The dialog control ID (passed to GetDlgItem)
   *
   * @param anchor Combination of Anchor flags specifying resize behavior
   *
   * @pre init_window() must be called first to establish layout dimensions
   *
   * @pre index must be in range [0, elements)
   *
   * @post Control is registered in _constraints at the given index
   *
   * @post Control's current position/size and anchor settings are recorded
   *
   * @warning Windows API calls are synchronous and may block if window is busy
   *
   * @see Anchor
   */
  void init_anchor(const HWND parent, const uint8_t index, const int id,
                   const Anchor anchor) noexcept {
    HE_GUI_FRAMEWORK_ASSUME(index < elements);
    // Retrieve the control's window handle from the dialog
    const auto handle = GetDlgItem(parent, id);

    // Get the control's coordinates in screen space
    Rect window [[indeterminate]];
    GetWindowRect(handle, &window);

    // Convert the top-left corner from screen to client coordinates
    Point client_point(window.x(), window.y());
    ScreenToClient(parent, &client_point);

    // Create a Rect representing the control's position/size in client space
    const Rect client_area(client_point, window);

    // Store the constraint information
    _constraints.init(this, index, handle, client_area, anchor);
  }

  /**
   * @brief Resizes all managed controls based on the new window dimensions.
   *
   * The primary method called in response to WM_SIZE messages. Recalculates the
   * position and size of each registered control based on its anchor
   * constraints and the new window dimensions. Uses deferred window positioning
   * for efficiency.
   *
   * **Algorithm:**
   * 1. Update stored window dimensions
   * 2. For each registered control:
   *    a. Calculate new position/size based on anchor flags:
   *       - **Left anchor**: left edge fixed from layout left + margin
   *       - **Right anchor**: right edge fixed from layout right - margin
   *       - **HorizontalStretch**: both edges move with margins
   *       - **Top anchor**: top edge fixed from layout top + margin
   *       - **Bottom anchor**: bottom edge fixed from layout bottom - margin
   *       - **VerticalStretch**: both edges move with margins
   *    b. Queue the window update via DeferWindowPos
   * 3. Apply all updates atomically via EndDeferWindowPos
   *
   * @param size_ New client area size in pixels (LPARAM from WM_SIZE)
   *
   * @pre Controls must be registered via init_anchor() before calling
   *
   * @post All managed controls are repositioned and resized atomically
   *
   * @post Internal _size is updated to new dimensions
   *
   * @note Uses BeginDeferWindowPos/EndDeferWindowPos for batched updates,
   *       minimizing window redraws and providing atomic-like behavior
   *
   * @note The deferred position update uses SWP_NOZORDER | SWP_NOACTIVATE flags
   *
   * @warning Should only be called from WM_SIZE message handler
   *
   * @see WM_SIZE message
   */
  auto resize(const LPARAM size_) noexcept {
    const Size window(LOWORD(size_), HIWORD(size_));

    // clang-format off
    // Start batching window position updates
    auto hdwp = BeginDeferWindowPos(static_cast<int>(_constraints.handles.size()));

    // Process each registered control
    for (uint8_t i = 0; i != _constraints.handles.size(); ++i) [[likely]] {
      Rect control [[indeterminate]];

      // Calculate new horizontal position based on anchor flags
      if (has_flag(_constraints.anchors[i], Anchor::Left)) {
        // Left-anchored: maintain fixed distance from left edge
        control.right = _constraints.margins[i].left + _constraints.widths[i];
        control.left =  _constraints.margins[i].left;

      } else if (has_flag(_constraints.anchors[i], Anchor::Right)) {
        // Right-anchored: maintain fixed distance from right edge
        control.right = window.width() - _constraints.margins[i].right;
        control.left =  control.right -  _constraints.widths[i];

      } else if (has_flag(_constraints.anchors[i], Anchor::HorizontalStretch)) {
        // Horizontally stretched: expand/contract with window width
        control.right = window.width() - _constraints.margins[i].right;
        control.left = _constraints.margins[i].left;
      }

      // Calculate new vertical position based on anchor flags
      if (has_flag(_constraints.anchors[i], Anchor::Top)) {
        // Top-anchored: maintain fixed distance from top edge
        control.bottom = _constraints.margins[i].top + _constraints.heights[i];
        control.top =    _constraints.margins[i].top;

      } else if (has_flag(_constraints.anchors[i], Anchor::Bottom)) {
        // Bottom-anchored: maintain fixed distance from bottom edge
        control.bottom = window.height() - _constraints.margins[i].bottom;
        control.top =    control.bottom -  _constraints.heights[i];

      } else if (has_flag(_constraints.anchors[i], Anchor::VerticalStretch)) {
        // Vertically stretched: expand/contract with window height
        control.bottom = window.height() - _constraints.margins[i].bottom;
        control.top =   _constraints.margins[i].top;
      }

      // Queue the control position update
      hdwp = DeferWindowPos(hdwp, _constraints.handles[i], nullptr,
          control.left, control.top, control.width(), control.height(),
          SWP_NOZORDER | SWP_NOACTIVATE);
    }

    // Apply all queued updates atomically
    const auto ret = EndDeferWindowPos(hdwp);
    // clang-format on

    // Update size
    _size = window;

    return ret;
  }

  /**
   * @brief Returns the current size of the layout in pixels.
   *
   * @return Current size of the parent window's client area
   */
  [[nodiscard]] const auto &size() const noexcept { return _size; }

  /**
   * @brief Returns the minimum size specified for this layout.
   *        Useful for WM_GETMINMAXINFO where dimensions representation.
   *
   * @return Minimum size in pixels
   */
  [[nodiscard]] const auto &min_size() const noexcept { return _min_size; }

  /**
   * @brief Set system minimal sizes for window.
   *        Useful for WM_GETMINMAXINFO where dimensions representation.
   */
  [[nodiscard]] auto minmaxinfo(const LPARAM min_max_info) const noexcept {
    const auto MMI = reinterpret_cast<LPMINMAXINFO>(min_max_info);
    MMI->ptMinTrackSize = min_size();
    return TRUE;
  }

  /**
   * @brief Retrieves the HWND of a managed control by its index.
   *
   * @param index Zero-based index [0, elements) of the control
   *
   * @return HWND of the control at the specified index
   *
   * @pre index must be < elements
   */
  [[nodiscard]] constexpr auto handle(const uint8_t index) const noexcept {
    HE_GUI_FRAMEWORK_ASSUME(index < elements);
    return _constraints.handles[index];
  }

private:
  /**
   * @brief Adjusts the window's minimum size based on
   *        the specified client area size.
   *
   * @param window The HWND of the window to adjust.
   *
   * @param min_size The minimum size for the window client area.
   *
   * @see GetClientRect, AdjustWindowRectEx.
   */
  void adjust_window_min_sizes(const HWND window,
                               const Size &min_size) noexcept {
    Rect client(min_size);
    AdjustWindowRectEx(&client, GetWindowLongW(window, GWL_STYLE), FALSE,
                       GetWindowLongW(window, GWL_EXSTYLE));
  }

  /// @brief Current size of the window client area in pixels
  [[no_unique_address]] Size _size [[indeterminate]];
  /// @brief Minimum allowable size for the window client area in pixels
  [[no_unique_address]] Size _min_size [[indeterminate]];
  /// @brief Storage for all control constraints
  [[no_unique_address]] Constraints<elements> _constraints [[indeterminate]];
};

//---------------------------------------------------------------------------

#ifdef HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES
/**
 * @return dpi for window
 */
[[nodiscard]] static auto dpi(const HWND window) noexcept {
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DPI_FOR_WINDOW
  // Use per-window DPI
  return GetDpiForWindow(window);
#else
  // Get device caps from device context.
  const auto dc = GetDC(window);
  const auto dpiY = static_cast<LONG>(GetDeviceCaps(dc, LOGPIXELSY));
  ReleaseDC(window, dc);
  return dpiY;
#endif
}

/**
 * @brief Convert coordinates from logical with USER_DEFAULT_SCREEN_DPI to
 *        physical for dpi.
 *
 * @return physical coordinates.
 */
[[nodiscard]] constexpr auto to_physical(const LONG logical,
                                         const UINT dpi) noexcept {
  return std::lroundf(static_cast<float>(logical) * static_cast<float>(dpi) /
                      static_cast<float>(USER_DEFAULT_SCREEN_DPI));
}

/**
 * @brief Convert coordinates from logical with USER_DEFAULT_SCREEN_DPI to
 *        physical for dpi.
 *
 * @return physical coordinates.
 */
[[nodiscard]] constexpr auto to_physical(const Size &logical,
                                         const UINT dpi) noexcept {
  return Size(to_physical(logical.width(), dpi),
              to_physical(logical.height(), dpi));
}

/**
 * @brief Convert coordinates from logical with USER_DEFAULT_SCREEN_DPI to
 *        physical for dpi.
 *
 * @return physical coordinates.
 */
constexpr void to_physical(RECT &logical_result, const UINT dpi) noexcept {
  logical_result.left = to_physical(logical_result.left, dpi);
  logical_result.top = to_physical(logical_result.top, dpi);
  logical_result.right = to_physical(logical_result.right, dpi);
  logical_result.bottom = to_physical(logical_result.bottom, dpi);
}

/**
 * @brief Convert coordinates from physical with dpi to logical with
 *        USER_DEFAULT_SCREEN_DPI.
 *
 * @return logical coordinates.
 */
[[nodiscard]] constexpr auto to_logical(const LONG physical,
                                        const UINT dpi) noexcept {
  return std::lroundf(static_cast<float>(physical) *
                      static_cast<float>(USER_DEFAULT_SCREEN_DPI) /
                      static_cast<float>(dpi));
}

/**
 * @brief Convert coordinates from physical with dpi to logical with
 *        USER_DEFAULT_SCREEN_DPI.
 *
 * @return logical coordinates.
 */
[[nodiscard]] constexpr auto to_logical(const Size &physical,
                                        const UINT dpi) noexcept {
  return Size(to_logical(physical.width(), dpi),
              to_logical(physical.height(), dpi));
}

/**
 * @brief Convert coordinates from physical with dpi to logical with
 *        USER_DEFAULT_SCREEN_DPI.
 *
 * @return logical coordinates.
 */
constexpr void to_logical(RECT &physical_result, const UINT dpi) noexcept {
  physical_result.left = to_logical(physical_result.left, dpi);
  physical_result.top = to_logical(physical_result.top, dpi);
  physical_result.right = to_logical(physical_result.right, dpi);
  physical_result.bottom = to_logical(physical_result.bottom, dpi);
}
#endif

//---------------------------------------------------------------------------

#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE_TEST_WIN32_HELPER_REALIZATION
namespace Colors {

/**
 * All COLOR_* indices accepted by GetSysColor()/SetSysColors().
 *
 * COLOR_SCROLLBAR .. COLOR_MENUBAR are the standard system-color indices.
 *
 * The array intentionally contains the actual indices instead of assuming that
 * every integer in the range is a unique semantic color.
 *
 * COLOR_DESKTOP == COLOR_BACKGROUND, so it is intentionally omitted.
 */
constexpr static const auto indexes =
    std::to_array<INT>({COLOR_SCROLLBAR,
                        COLOR_BACKGROUND,
                        COLOR_ACTIVECAPTION,
                        COLOR_INACTIVECAPTION,
                        COLOR_MENU,
                        COLOR_WINDOW,
                        COLOR_WINDOWFRAME,
                        COLOR_MENUTEXT,
                        COLOR_WINDOWTEXT,
                        COLOR_CAPTIONTEXT,
                        COLOR_ACTIVEBORDER,
                        COLOR_INACTIVEBORDER,
                        COLOR_APPWORKSPACE,
                        COLOR_HIGHLIGHT,
                        COLOR_HIGHLIGHTTEXT,
                        COLOR_BTNFACE,
                        COLOR_BTNSHADOW,
                        COLOR_GRAYTEXT,
                        COLOR_BTNTEXT,
                        COLOR_INACTIVECAPTIONTEXT,
                        COLOR_BTNHIGHLIGHT,
                        COLOR_3DDKSHADOW,
                        COLOR_3DLIGHT,
                        COLOR_INFOTEXT,
                        COLOR_INFOBK,
                        COLOR_HOTLIGHT,
                        COLOR_GRADIENTACTIVECAPTION,
                        COLOR_GRADIENTINACTIVECAPTION,
                        COLOR_MENUHILIGHT,
                        COLOR_MENUBAR});

/**
 * @brief Complete snapshot of system colors.
 *
 * The values are indexed by the corresponding COLOR_* value:
 *
 *   colors[COLOR_WINDOW]
 *   colors[COLOR_WINDOWTEXT]
 *
 * etc.
 */
class Colors final {
  [[no_unique_address]] std::array<COLORREF, indexes.size()> _values
      [[indeterminate]];

public:
  /// @brief Get a system color by its COLOR_* index.
  [[nodiscard]] constexpr const COLORREF &
  operator[](const INT index) const noexcept {
    return _values[index];
  }

  /// @brief Get a mutable system color by its COLOR_* index.
  [[nodiscard]] constexpr COLORREF &operator[](const INT index) noexcept {
    return _values[index];
  }

  [[nodiscard]] constexpr LPCOLORREF data() noexcept { return _values.data(); }

  [[nodiscard]] constexpr int size() const noexcept { return _values.size(); }
};

/**
 * @brief Get all system colors.
 *
 * system provides GetSysColor() only as a scalar API, so the complete
 * system-color table is collected with one GetSysColor() call per entry.
 */
[[nodiscard]] static Colors colors() noexcept {
  Colors result [[indeterminate]];

  for (const auto i : indexes) {
    result[i] = GetSysColor(i);
  }

  return result;
}

/**
 * @brief Set all system colors.
 *
 * SetSysColors() accepts an array of COLOR_* indices and an array of COLORREF
 * values. System broadcasts WM_SYSCOLORCHANGE after a successful change and
 * repaints affected visible windows.
 */
[[nodiscard]]
static bool set_colors(Colors &&new_values) noexcept {
  return SetSysColors(new_values.size(), indexes.data(), new_values.data()) !=
         FALSE;
}

/**
 * @brief Windows/DWM colors.
 *
 * There is no single global Windows 10/11 "color palette" exposed through DWM.
 *
 * DWM provides:
 *
 *   - a global colorization/accent color and opaque;
 *   - per-window caption color;
 *   - per-window caption text color;
 *   - per-window border color.
 */
struct DWMColors final {
  /**
   * @brief Global DWM colorization color in 0xAARRGGBB format.
   *
   * This is NOT a COLORREF.
   */
  [[no_unique_address]] DWORD colorization_argb [[indeterminate]];

  [[no_unique_address]] BOOL colorization_opaque [[indeterminate]];

  /// @brief DWM window border color.
  [[no_unique_address]] COLORREF border [[indeterminate]];

  /// @brief DWM window caption/title-bar color.
  [[no_unique_address]] COLORREF caption [[indeterminate]];

  /// @brief DWM window caption text color.
  [[no_unique_address]] COLORREF text [[indeterminate]];

  /// @brief both true when DwmGetColorizationColor() succeeded.
  [[no_unique_address]] bool has_window_colors [[indeterminate]];

  ///
  [[no_unique_address]] bool has_colorization [[indeterminate]];
};

/**
 * @brief Get DWM colors for Windows 10/11.
 *
 * DwmGetColorizationColor() is queried independently because it is a global DWM
 * value.
 *
 * DWMWA_BORDER_COLOR, DWMWA_CAPTION_COLOR and DWMWA_TEXT_COLOR are per-window
 * attributes introduced for Windows 11 build 22000.
 *
 * On unsupported Windows versions the corresponding values remain zero and
 * has_window_colors stays false.
 */
[[nodiscard]]
static DWMColors dwm_colors(const HWND window) noexcept {
  DWMColors result;

  if (SUCCEEDED(DwmGetColorizationColor(&result.colorization_argb,
                                        &result.colorization_opaque))) {
    result.has_colorization = true;
  }

  if (SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_BORDER_COLOR,
                                      &result.border, sizeof(result.border))) &&
      SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_CAPTION_COLOR,
                                      &result.caption,
                                      sizeof(result.caption))) &&
      SUCCEEDED(DwmGetWindowAttribute(window, DWMWA_TEXT_COLOR, &result.text,
                                      sizeof(result.text)))) {
    result.has_window_colors = true;
  }

  return result;
}

/**
 * @brief Convert a DWM 0xAARRGGBB color to a COLORREF.
 *
 * DWM uses:
 *
 *   0xAARRGGBB
 *
 * while COLORREF uses:
 *
 *   0x00BBGGRR
 */
[[nodiscard]] constexpr static inline COLORREF
argb_to_colorref(const DWORD value) noexcept {
  return RGB((value >> 16) & 0xFF, (value >> 8) & 0xFF, value & 0xFF);
}

} // namespace Colors

#endif

//---------------------------------------------------------------------------

#if defined _M_IX86
#pragma comment(                                                               \
    linker,                                                                    \
    "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_X64
#pragma comment(                                                               \
    linker,                                                                    \
    "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#else
#pragma comment(                                                               \
    linker,                                                                    \
    "/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

#ifdef HE_GUI_FRAMEWORK_SUPPORT_LINK_WINDOW
#pragma comment(lib, "comctl32.lib")
#endif

#pragma comment(lib, "user32.lib")

#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "uxtheme.lib")
#endif

#else

// TODO: Implement Qt GUI support

#endif

} // namespace GUI

#endif
