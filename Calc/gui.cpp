/*
 * Copyright 2009-present Elle Solomina, a.rainman on gmail point com
 */

/**
 * gui.cpp : Defines the user iteraction behaviors for the Calc.
 */

#include "pch.hpp"

#include "formatter.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#ifdef CALC_TESTS_ENABLED
#include "tests.hpp"
#endif

#include "gui.hpp"
//---------------------------------------------------------------------------
/**
 * It's possible to disable this larger code from Calc GUI because Unicode input
 * are really rare and very expensive to parse.
 */
#define CALC_GUI_SUPPORT_UNICODE_INPUT

//---------------------------------------------------------------------------
#ifdef CALC_GUI_SUPPORT_UNICODE_INPUT
#include "gui_unicode_normalizer.hpp"
#ifdef CALC_TESTS_ENABLED
/// TODO: needs separation of GUI tests from HE_GUI_FRAMEWORK tests.
#define CALC_GUI_TESTS_ENABLED
#include "gui_unicode_normalizer_tests.hpp"
#endif
#endif
//---------------------------------------------------------------------------

namespace GUI {

#ifdef _WIN32

#include "resource.h" // GUI symbols

/**
 * @brief Calc GUI window and also it's application itself.
 *
 * @warning [[indeterminate]] is used because before init window isn't usable.
 *          That is the system API requirements.
 */
class CalcApp final {
  /**
   * @brief Calc GUI configuration.
   * Matches RC and system internals for correct work.
   */
  static constexpr const Size _min_window_size{375, 171};
  static constexpr const uint8_t _gui_elements{3};
  static constexpr const uint8_t _default_shift{100};

  static constexpr const auto _config_reg_key{
      L"Software\\HedgehogInTheCPP\\Calc"};

  /// @see https://learn.microsoft.com/windows/win32/controls/em-limittext
  static constexpr uint32_t _input_max_length =
#ifdef HE_GUI_FRAMEWORK_SUPPORT_SET_LIMIT_TEXT
      Calc::user_input_max;
#else
#warning                                                                       \
    "Calc tests require HE_GUI_FRAMEWORK_SUPPORT_SET_LIMIT_TEXT and user input is limited to 30000 characters"
      // Max units for Edit control and can't be changed:
      30000;
#endif

public:
  /*
   * @brief This is the basic initialization of the application.
   *
   * @warning Should be called before WinMain!
   *
   * @see create(), init()
   */
  inline CalcApp() noexcept {
#ifdef _DEBUG
    setup_crt_leak_check();
#endif
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
    init_uxtheme_callers();
#endif
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES
    /**
     * Calc is system DPI aware. It for the DPI value once at start. If the DPI
     * changes application will be automatically scaled up or down by the
     * system. Analog to
     * SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_SYSTEM_AWARE);
     */
    SetProcessDPIAware();
#endif
#ifdef HE_GUI_FRAMEWORK_SUPPORT_AUTO_RESTART
    /**
     * Calc automatically restarted after a crash, system shutdown or reboot or
     * user session end.
     */
    RegisterApplicationRestart(nullptr, FALSE);
#endif
  }

  CalcApp(CalcApp const &) = delete;
  CalcApp &operator=(CalcApp const &) = delete;
  CalcApp(CalcApp &&) = delete;

  constexpr inline ~CalcApp() noexcept = default;

  /**
   * @brief Perform calculation from the GUI
   *
   * @param wP WPARAM from the window message.
   *
   *      System UTF-16 input (EditView)
   *              ↓
   *      Unicode normalization (Normalizer)
   *              ↓
   *       ASCII expression (_equasion)
   *              ↓
   *            Lexer
   *              ↓
   *            Parser
   *              ↓
   *            Token
   *              ↓
   *            Result
   *              ↓
   *    ASCII to system UTF-16 (set_result implicit),
   *    or if something went wrong (set_exception implicit)
   *              ↓
   *     System UTF-16 result
   */
  [[nodiscard]] auto perform_calculation(const WPARAM wP) noexcept {
    if (LOWORD(wP) == IDC_BUTTON_CALC && HIWORD(wP) == BN_CLICKED) {
      const EditView input(_layout.handle(0));

      try {
        Calc::Token result [[indeterminate]];
#ifdef CALC_GUI_SUPPORT_UNICODE_INPUT
        const Normalizer to_ascii(input.text(), input.length(), _equasion);
        if (input.length() != to_ascii.normalized()) [[unlikely]] {
          result.position = to_ascii.normalized();
#else
        input.read(CP_ACP, _equasion);
        if (input.length() != _equasion.length()) [[unlikely]] {
          token.position = _equasion.length();
#endif
          issue(result, Calc::Issue::unparsable);
        } else {
          Calc::Lexer lexer(_equasion);
          Calc::Parser parser(lexer);
          parser.result(result);
        }

        Calc::Result text [[indeterminate]];
        set_result(text.data(), Calc::format(result, text));
      } catch (const std::exception &e) {
        set_exception(e.what());
      }
    }

    return TRUE;
  }

  /**
   * @brief Close Calc GUI and save program data.
   */
  [[nodiscard]] auto close(const HWND window) const noexcept {
    save_program_data(window);
    return EndDialog(window, EXIT_SUCCESS);
  }

  /**
   * @brief Create Calc GUI.
   *
   * @warning call init before any usage of any functionality!
   *
   * @see init()
   */
  [[nodiscard]] static auto create(const HINSTANCE instance,
                                   DLGPROC main_proc) noexcept {
    if (SUCCEEDED(DialogBoxParamW(instance, MAKEINTRESOURCEW(IDD_CALC_DIALOG),
                                  nullptr, main_proc,
                                  reinterpret_cast<LPARAM>(instance)))) {
      return EXIT_SUCCESS;
    } else {
      return EXIT_FAILURE;
    }
  }

  /**
   * @brief Initialize Calc GUI and load user data into it.
   *
   * @warning call create first!
   *
   * @see create()
   */
  [[nodiscard]] auto init(const HWND main_window,
                          const LPARAM lParam) noexcept {
    set_icons(main_window, reinterpret_cast<HINSTANCE>(lParam));

    About::add_to_system_menu(main_window);

    layout_init(main_window);
#ifdef HE_GUI_FRAMEWORK_SUPPORT_EXTENDENT_STYLES
    /**
     * Allow any EOL for input because the Normalizer converts it to a space,
     * this also speedup and cleanup formatting.
     */
#ifdef CALC_GUI_TESTS_ENABLED
    set_extended_style(_layout.handle(1), ES_EX_ALLOWEOL_ALL);
#endif
    set_extended_style(_layout.handle(0), ES_EX_ALLOWEOL_ALL);
#else
#warning                                                                       \
    "Calc require HE_GUI_FRAMEWORK_SUPPORT_EXTENDENT_STYLES for user input can process all EOL characters."
#endif
#ifdef HE_GUI_FRAMEWORK_SUPPORT_SET_LIMIT_TEXT
    set_text_limit(_layout.handle(0), _input_max_length);
#endif

    try {
      // Allocate user input memory nearby
      _equasion.reserve(_input_max_length * 4);
#ifdef CALC_GUI_TESTS_ENABLED
      gui_tests();
#endif
      load_program_data(main_window);
    } catch (const std::exception &e) {
      set_exception(e.what());
    }

#ifdef CALC_GUI_TESTS_ENABLED
    goto_end_of_text(_layout.handle(1));
#endif
    goto_end_of_text(_layout.handle(0));

    return TRUE;
  }

  /// @brief Resize Calc window.
  [[nodiscard]] auto resize(const LPARAM size) noexcept {
    return _layout.resize(size);
  }

  /// @brief Set system minimal sizes for Calc window.
  [[nodiscard]] auto minmaxinfo(const LPARAM min_max_info) const noexcept {
    return _layout.minmaxinfo(min_max_info);
  }

  /// @brief Initialize layout helper for resizing.
  inline void layout_init(const HWND main_window) noexcept {
    // clang-format off
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES
    _dpi = dpi(main_window);
    _layout.init_min_sizes(main_window, to_physical(_min_window_size, _dpi));
#else
    _layout.init_min_sizes(main_window, _min_window_size);
#endif
    _layout.init_window(main_window);
    _layout.init_anchor(main_window, 0, IDC_EDIT_INPUT,  Anchor::HorizontalStretch | Anchor::VerticalStretch);
    _layout.init_anchor(main_window, 1, IDC_EDIT_RESULT, Anchor::Right | Anchor::Bottom);
    _layout.init_anchor(main_window, 2, IDC_BUTTON_CALC, Anchor::Right | Anchor::Bottom);
                       static_assert(3 == _gui_elements);
    // clang-format on
  }
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
  [[nodiscard]] constexpr inline auto &theme() noexcept { return _theme; }
#endif
  [[nodiscard]] constexpr inline auto &about() noexcept { return _about; }

private:
#ifdef CALC_GUI_TESTS_ENABLED
  /**
   * @brief Run tests for Unicode Normalizer and HE_GUI_FRAMEWORK
   *
   * @return Tests result to the result Edit
   *
   * @see normalizer_tests, Normalizer, Edit, EditView
   */
  void gui_tests() {
    std::string test_result [[indeterminate]];
    test_result.resize(_input_max_length);
    auto test_result_end = test_result.data();

    using namespace std::chrono;
    const auto start = steady_clock::now();
#ifdef CALC_TESTS_DEV_ENABLED // Development
    uint32_t failed = 0;
#else // Performance
    std::wstring input;
    input.reserve(_input_max_length);
    constexpr uint32_t repeat = 1'000'000;
    for (auto i{repeat + 1}; --i != 0;)
#endif
    for (const auto &test : normalizer_tests) {

#ifdef CALC_TESTS_DEV_ENABLED // Development

      // Write UTF-8 text to the input Edit
      {
        Edit input(_layout.handle(0), _input_max_length);
        input.write(CP_UTF8, test.input);
      }

      // Read UTF-16 text from the input EditView
      const EditView input(_layout.handle(0));
      // Convert UTF-16 text to ASCII representation
      const Normalizer to_ascii(input.text(), input.length(), _equasion);

      const auto to_ascii_failed = input.length() != to_ascii.normalized();
      const auto unexpected =
          test.failed != to_ascii_failed || test.output != _equasion;
      if (unexpected) {
        ++failed;
      }

      test_result_end = fmt::format_to(
          test_result_end,
          FMT_COMPILE("Test: {}, {},\"{}\"\n"
                      "should fail = {} is failed = {}\n"
                      "output = {},\"{}\"\n"
                      "expect = {},\"{}\"\n\n"),
          unexpected ? "FAILED" : "OK", input.length(), test.input, test.failed,
          to_ascii_failed, _equasion.length(), _equasion, test.output.length(),
          test.output);

#else // Performance

        // Convert UTF-8 text to the UTF-16 text for the test
        input.resize_and_overwrite(
            input.capacity(),
            std::bind_front(multi_byte_to_wide_char, CP_UTF8, test.input.data(),
                            static_cast<UINT>(test.input.length())));

        // Convert UTF-16 text to ASCII representation with normalization
        [[maybe_unused]] Normalizer normalizer(
            input.data(), static_cast<UINT>(input.length()), _equasion);
#endif
    }

    const auto end = steady_clock::now();
    test_result_end = fmt::format_to(
        test_result_end,
#ifdef CALC_TESTS_DEV_ENABLED
        FMT_COMPILE("GUI {}|{}, {}us/case"), // not μ nor µ is working here
        normalizer_tests.size() - static_cast<size_t>(failed), failed,
        duration_cast<microseconds>((end - start) / normalizer_tests.size())
#else // Performance
        FMT_COMPILE("Normalizer {}ns/case."),
        duration_cast<nanoseconds>((end - start) /
                                   (normalizer_tests.size() * repeat))
#endif
            .count());

    Edit result(_layout.handle(1), _input_max_length);
    result.write(CP_UTF8, test_result.data(), test_result_end);
  }
#endif
  /**
   * @brief Set exception text to the result Edit
   */
  void set_exception(const char *text) const noexcept {
    set_text(_layout.handle(1), text);
  }

  /**
   * @brief Set result text to the result Edit
   */
  void set_result(char *text, char *text_end) const noexcept {
    set_text(_layout.handle(1), text, text_end);
  }

  /**
   * @brief Load Calc data from the system database
   */
  void load_program_data(const HWND main_window) {
    _program_data_saved = false;
    Edit input(_layout.handle(0), _input_max_length);
    const RegRead reg(HKEY_CURRENT_USER, _config_reg_key);
#ifdef CALC_TESTS_ENABLED
    input.write(CP_UTF8, Calc::tests());
#else
    input.set_size(reg.read(L"input", input.data(), input.max_size()));
#endif
    const auto flags = reg.read(L"flags");
    const auto show = reg.read(L"showCmd");

    const auto left = reg.read(L"left");
    const auto top = reg.read(L"top");
    const auto right = reg.read(L"right");
    const auto bottom = reg.read(L"bottom");
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES
    const auto saved_dpi = reg.read(L"savedDpi");
#endif
    WINDOWPLACEMENT wp [[indeterminate]];
    wp.length = sizeof(wp);
    wp.flags = static_cast<UINT>(flags ? *flags : 0);
    wp.showCmd = static_cast<UINT>(show ? *show : SW_SHOWNORMAL);

    if (left && top && right && bottom) {
      // -> use saved position
      wp.rcNormalPosition.left = *left;
      wp.rcNormalPosition.top = *top;
      wp.rcNormalPosition.right = *right;
      wp.rcNormalPosition.bottom = *bottom;
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES
      if (saved_dpi) {
        // -> use with saved dpi
        to_physical(wp.rcNormalPosition, *saved_dpi);
      }
#endif
    } else {
      // -> use default position
      wp.rcNormalPosition = Rect(_layout.min_size(),
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES
                                 to_physical(_default_shift, _dpi)
#else
                                 _default_shift
#endif
      );
    }
    SetWindowPlacement(main_window, &wp);
  }

public:
  /**
   * @brief Save Calc data to the system database
   */
  void save_program_data(const HWND main_window) const noexcept {
    if (_program_data_saved) {
      return;
    } else {
      _program_data_saved = true;
    }
    const RegWrite reg(HKEY_CURRENT_USER, _config_reg_key);
#ifndef CALC_TESTS_ENABLED
    const EditView input(_layout.handle(0));
    reg.write(L"input", input.data(), input.size());
#endif
    WINDOWPLACEMENT wp [[indeterminate]];
    wp.length = sizeof(wp);
    GetWindowPlacement(main_window, &wp);
    reg.write(L"flags", wp.flags);
    reg.write(L"showCmd", wp.showCmd);
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES
    reg.write(L"savedDpi", _dpi);
    to_logical(wp.rcNormalPosition, _dpi);
#endif
    reg.write(L"left", wp.rcNormalPosition.left);
    reg.write(L"top", wp.rcNormalPosition.top);
    reg.write(L"right", wp.rcNormalPosition.right);
    reg.write(L"bottom", wp.rcNormalPosition.bottom);
  }

private:
  /**
   * @brief About window helpers
   */
  struct About {
    /// @brief Add "About..." menu item to system menu for main window.
    static inline void add_to_system_menu(const HWND main_window) noexcept {
      const auto system_menu = GetSystemMenu(main_window, FALSE);
      AppendMenuW(system_menu, MF_SEPARATOR, FALSE, nullptr);
      AppendMenuW(system_menu, MF_STRING, IDM_ABOUTBOX, L"&About...");
    }

    /// @brief Create about window
    [[nodiscard]] static BOOL create(const HWND main_window, WPARAM wParam,
                                     DLGPROC about_proc) noexcept {
      // IDM_ABOUTBOX must be in the system command range.
      static_assert(IDM_ABOUTBOX < 0xF000);
      static_assert((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
      if ((wParam & 0xFFF0) == IDM_ABOUTBOX &&
          SUCCEEDED(DialogBoxParamW(GetModuleHandleW(nullptr),
                                    MAKEINTRESOURCEW(IDD_ABOUTBOX), main_window,
                                    about_proc, FALSE))) {
        return TRUE;
      } else {
        return FALSE;
      }
    }
#ifdef HE_GUI_FRAMEWORK_SUPPORT_LINK_WINDOW
    /// @brief Open homepage of the Calc
    [[nodiscard]] static BOOL open_homepage(const HWND about_window,
                                            const LPARAM lParam) noexcept {
      return open_link(about_window, lParam, IDC_LINK_HOMEPAGE);
    }
#else
#warning                                                                       \
    "Calc homepage link in About needs HE_GUI_FRAMEWORK_SUPPORT_LINK_WINDOW"
#endif
    /// @brief Close about window
    [[nodiscard]] static BOOL close(const HWND about_window,
                                    const WPARAM wParam) noexcept {
      if (LOWORD(wParam) == IDCANCEL) {
        return EndDialog(about_window, FALSE);
      } else {
        return FALSE;
      }
    }
  };

  constexpr static About _about [[indeterminate]];

  /**
   * @brief Set Calc icons (small and big)
   *
   * @param main_window Handle to the application window.
   *
   * @param instance Handle to the application instance.
   */
  static void set_icons(const HWND main_window,
                        const HINSTANCE instance) noexcept {
    // clang-format off
    set_application_icons(main_window, instance,
        MAKEINTRESOURCEW(IDR_MAINFRAME_SMALL),
        MAKEINTRESOURCEW(IDR_MAINFRAME_BIG));
    // clang-format on
  }

  [[no_unique_address]] std::string _equasion [[indeterminate]];

  [[no_unique_address]] Layout<_gui_elements> _layout [[indeterminate]];
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
  [[no_unique_address]] Theme _theme [[indeterminate]];
#endif
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DPI_CHANGES
  [[no_unique_address]] UINT _dpi [[indeterminate]];
#endif
  [[no_unique_address]] mutable bool _program_data_saved [[indeterminate]];
};

static CalcApp calc_app;

/// @brief About dialog callback processing (resource-based).
static INT_PTR CALLBACK about_proc(const HWND about_window, const UINT message,
                                   const WPARAM wParam,
                                   const LPARAM lParam) noexcept {
  switch (message) {
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
  case WM_INITDIALOG:
    calc_app.theme().apply(about_window);
    return TRUE;
  case WM_CTLCOLORDLG:
    return calc_app.theme().dialog_background();
  case WM_CTLCOLORSTATIC:
    return calc_app.theme().static_control(wParam);
  case WM_SYSCOLORCHANGE:
    calc_app.theme().apply(about_window, true);
    return TRUE;
#endif
#ifdef HE_GUI_FRAMEWORK_SUPPORT_LINK_WINDOW
  case WM_NOTIFY:
    return calc_app.about().open_homepage(about_window, lParam);
#endif
  case WM_COMMAND:
    return calc_app.about().close(about_window, wParam);
  default:
    return FALSE;
  }
}

/// @brief dialog callback processing (resource-based).
static INT_PTR CALLBACK main_proc(const HWND main_window, const UINT message,
                                  const WPARAM wParam,
                                  const LPARAM lParam) noexcept {
  switch (message) {
  case WM_GETMINMAXINFO:
    return calc_app.minmaxinfo(lParam);
  case WM_SIZE:
    return calc_app.resize(lParam);
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
  case WM_CTLCOLORDLG:
    return calc_app.theme().dialog_background();
  case WM_CTLCOLOREDIT:
    return calc_app.theme().edit(wParam);
  case WM_CTLCOLORSTATIC:
    return calc_app.theme().static_control(wParam);
  case WM_SYSCOLORCHANGE:
    calc_app.theme().apply(main_window, true, true);
    return TRUE;
#endif
  case WM_COMMAND:
    return calc_app.perform_calculation(wParam);
  case WM_SYSCOMMAND:
    return calc_app.about().create(main_window, wParam, about_proc);
  case WM_INITDIALOG:
#ifdef HE_GUI_FRAMEWORK_SUPPORT_DARK_MODE
    calc_app.theme().init(main_window);
#endif
    return calc_app.init(main_window, lParam);
  case WM_ENDSESSION:
    if (wParam) {
      calc_app.save_program_data(main_window);
    }
    return TRUE;
  case WM_CLOSE:
    return calc_app.close(main_window);
  default:
    return FALSE;
  }
}

} // namespace GUI

/// @brief Calc entrypoint in Win32 GUI
int WINAPI WinMain(const GUI::HINSTANCE instance,
                   const GUI::HINSTANCE /*prev_instance*/,
                   const GUI::LPSTR /*cmd_line*/, const int /*cmd_show*/) {
  return GUI::calc_app.create(instance, GUI::main_proc);
}

#else

} // namespace GUI

// TODO Qt

/// @brief Calc entrypoint in Qt mode
[[noreturn]] int main(int /*argc*/, char ** /*argv[]*/) {
  fmt::print(FMT_COMPILE("Calc doesn't support your platform yet.\n"));
}

#endif
