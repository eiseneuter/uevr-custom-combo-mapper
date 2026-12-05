#include <Windows.h>
#include <Xinput.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>

#include <uevr/Plugin.hpp>

namespace {
constexpr float SHORT_MAX_F = 32767.0f;
constexpr uint8_t TRIGGER_THRESHOLD = 30;
constexpr float AXIS_ACTIVATION_THRESHOLD = 0.5f;
constexpr std::wstring_view CONFIG_RELATIVE_PATH = L"scripts\\custom_combo_config.cfg";
constexpr std::string_view LUA_CONFIG_EVENT = "CustomCombo.Config";

enum class ComboInput : uint8_t {
    None,
    LGrip,
    RGrip,
    LT,
    RT,
    A,
    B,
    X,
    Y,
    L3,
    R3,
    RStickUp,
    RStickDown,
    RStickLeft,
    RStickRight,
    LStickUp,
    LStickDown,
    LStickLeft,
    LStickRight,
};

constexpr size_t COMBO_INPUT_COUNT = static_cast<size_t>(ComboInput::LStickRight) + 1;

enum class OutputActionType : uint8_t {
    GamepadButton,
    GamepadLeftTrigger,
    GamepadRightTrigger,
    Key,
    MouseLeft,
    MouseRight,
    MouseMiddle,
    MouseBack,
    MouseForward,
    MouseWheelUp,
    MouseWheelDown,
};

struct OutputDefinition {
    const char* key;
    const char* label;
    OutputActionType type;
    uint16_t value;
};

constexpr auto OUTPUT_DEFINITIONS = std::to_array<OutputDefinition>({
    {"dpad_up", "DPad Up", OutputActionType::GamepadButton, XINPUT_GAMEPAD_DPAD_UP},
    {"dpad_down", "DPad Down", OutputActionType::GamepadButton, XINPUT_GAMEPAD_DPAD_DOWN},
    {"dpad_left", "DPad Left", OutputActionType::GamepadButton, XINPUT_GAMEPAD_DPAD_LEFT},
    {"dpad_right", "DPad Right", OutputActionType::GamepadButton, XINPUT_GAMEPAD_DPAD_RIGHT},
    {"back_select", "Back/Select", OutputActionType::GamepadButton, XINPUT_GAMEPAD_BACK},
    {"menu", "Menu", OutputActionType::GamepadButton, XINPUT_GAMEPAD_START},
    {"a", "A", OutputActionType::GamepadButton, XINPUT_GAMEPAD_A},
    {"b", "B", OutputActionType::GamepadButton, XINPUT_GAMEPAD_B},
    {"x", "X", OutputActionType::GamepadButton, XINPUT_GAMEPAD_X},
    {"y", "Y", OutputActionType::GamepadButton, XINPUT_GAMEPAD_Y},
    {"lb", "LB", OutputActionType::GamepadButton, XINPUT_GAMEPAD_LEFT_SHOULDER},
    {"rb", "RB", OutputActionType::GamepadButton, XINPUT_GAMEPAD_RIGHT_SHOULDER},
    {"lt", "LT", OutputActionType::GamepadLeftTrigger, 0},
    {"rt", "RT", OutputActionType::GamepadRightTrigger, 0},
    {"l3", "L3", OutputActionType::GamepadButton, XINPUT_GAMEPAD_LEFT_THUMB},
    {"r3", "R3", OutputActionType::GamepadButton, XINPUT_GAMEPAD_RIGHT_THUMB},
    {"space", "Space", OutputActionType::Key, VK_SPACE},
    {"enter", "Enter", OutputActionType::Key, VK_RETURN},
    {"escape", "Escape", OutputActionType::Key, VK_ESCAPE},
    {"tab", "Tab", OutputActionType::Key, VK_TAB},
    {"backspace", "Backspace", OutputActionType::Key, VK_BACK},
    {"left_shift", "Left Shift", OutputActionType::Key, VK_LSHIFT},
    {"right_shift", "Right Shift", OutputActionType::Key, VK_RSHIFT},
    {"left_ctrl", "Left Ctrl", OutputActionType::Key, VK_LCONTROL},
    {"right_ctrl", "Right Ctrl", OutputActionType::Key, VK_RCONTROL},
    {"left_alt", "Left Alt", OutputActionType::Key, VK_LMENU},
    {"right_alt", "Right Alt", OutputActionType::Key, VK_RMENU},
    {"caps_lock", "Caps Lock", OutputActionType::Key, VK_CAPITAL},
    {"key_a", "A", OutputActionType::Key, 'A'},
    {"key_b", "B", OutputActionType::Key, 'B'},
    {"key_c", "C", OutputActionType::Key, 'C'},
    {"key_d", "D", OutputActionType::Key, 'D'},
    {"key_e", "E", OutputActionType::Key, 'E'},
    {"key_f", "F", OutputActionType::Key, 'F'},
    {"key_g", "G", OutputActionType::Key, 'G'},
    {"key_h", "H", OutputActionType::Key, 'H'},
    {"key_i", "I", OutputActionType::Key, 'I'},
    {"key_j", "J", OutputActionType::Key, 'J'},
    {"key_k", "K", OutputActionType::Key, 'K'},
    {"key_l", "L", OutputActionType::Key, 'L'},
    {"key_m", "M", OutputActionType::Key, 'M'},
    {"key_n", "N", OutputActionType::Key, 'N'},
    {"key_o", "O", OutputActionType::Key, 'O'},
    {"key_p", "P", OutputActionType::Key, 'P'},
    {"key_q", "Q", OutputActionType::Key, 'Q'},
    {"key_r", "R", OutputActionType::Key, 'R'},
    {"key_s", "S", OutputActionType::Key, 'S'},
    {"key_t", "T", OutputActionType::Key, 'T'},
    {"key_u", "U", OutputActionType::Key, 'U'},
    {"key_v", "V", OutputActionType::Key, 'V'},
    {"key_w", "W", OutputActionType::Key, 'W'},
    {"key_x", "X", OutputActionType::Key, 'X'},
    {"key_y", "Y", OutputActionType::Key, 'Y'},
    {"key_z", "Z", OutputActionType::Key, 'Z'},
    {"digit_0", "0", OutputActionType::Key, '0'},
    {"digit_1", "1", OutputActionType::Key, '1'},
    {"digit_2", "2", OutputActionType::Key, '2'},
    {"digit_3", "3", OutputActionType::Key, '3'},
    {"digit_4", "4", OutputActionType::Key, '4'},
    {"digit_5", "5", OutputActionType::Key, '5'},
    {"digit_6", "6", OutputActionType::Key, '6'},
    {"digit_7", "7", OutputActionType::Key, '7'},
    {"digit_8", "8", OutputActionType::Key, '8'},
    {"digit_9", "9", OutputActionType::Key, '9'},
    {"minus", "- Minus", OutputActionType::Key, VK_OEM_MINUS},
    {"equals", "= Equals", OutputActionType::Key, VK_OEM_PLUS},
    {"plus", "+ Plus", OutputActionType::Key, VK_OEM_PLUS},
    {"caret", "^ Caret", OutputActionType::Key, VK_OEM_3},
    {"semicolon", "; Semicolon", OutputActionType::Key, VK_OEM_1},
    {"apostrophe", "' Apostrophe", OutputActionType::Key, VK_OEM_7},
    {"grave", "` Grave", OutputActionType::Key, VK_OEM_3},
    {"comma", ", Comma", OutputActionType::Key, VK_OEM_COMMA},
    {"period", ". Period", OutputActionType::Key, VK_OEM_PERIOD},
    {"slash", "/ Slash", OutputActionType::Key, VK_OEM_2},
    {"insert", "Insert", OutputActionType::Key, VK_INSERT},
    {"delete", "Delete", OutputActionType::Key, VK_DELETE},
    {"home", "Home", OutputActionType::Key, VK_HOME},
    {"end", "End", OutputActionType::Key, VK_END},
    {"page_up", "Page Up", OutputActionType::Key, VK_PRIOR},
    {"page_down", "Page Down", OutputActionType::Key, VK_NEXT},
    {"up_arrow", "Up Arrow", OutputActionType::Key, VK_UP},
    {"down_arrow", "Down Arrow", OutputActionType::Key, VK_DOWN},
    {"left_arrow", "Left Arrow", OutputActionType::Key, VK_LEFT},
    {"right_arrow", "Right Arrow", OutputActionType::Key, VK_RIGHT},
    {"f1", "F1", OutputActionType::Key, VK_F1},
    {"f2", "F2", OutputActionType::Key, VK_F2},
    {"f3", "F3", OutputActionType::Key, VK_F3},
    {"f4", "F4", OutputActionType::Key, VK_F4},
    {"f5", "F5", OutputActionType::Key, VK_F5},
    {"f6", "F6", OutputActionType::Key, VK_F6},
    {"f7", "F7", OutputActionType::Key, VK_F7},
    {"f8", "F8", OutputActionType::Key, VK_F8},
    {"f9", "F9", OutputActionType::Key, VK_F9},
    {"f10", "F10", OutputActionType::Key, VK_F10},
    {"f11", "F11", OutputActionType::Key, VK_F11},
    {"f12", "F12", OutputActionType::Key, VK_F12},
    {"print_screen", "Print Screen", OutputActionType::Key, VK_SNAPSHOT},
    {"scroll_lock", "Scroll Lock", OutputActionType::Key, VK_SCROLL},
    {"pause", "Pause", OutputActionType::Key, VK_PAUSE},
    {"numpad_0", "Numpad 0", OutputActionType::Key, VK_NUMPAD0},
    {"numpad_1", "Numpad 1", OutputActionType::Key, VK_NUMPAD1},
    {"numpad_2", "Numpad 2", OutputActionType::Key, VK_NUMPAD2},
    {"numpad_3", "Numpad 3", OutputActionType::Key, VK_NUMPAD3},
    {"numpad_4", "Numpad 4", OutputActionType::Key, VK_NUMPAD4},
    {"numpad_5", "Numpad 5", OutputActionType::Key, VK_NUMPAD5},
    {"numpad_6", "Numpad 6", OutputActionType::Key, VK_NUMPAD6},
    {"numpad_7", "Numpad 7", OutputActionType::Key, VK_NUMPAD7},
    {"numpad_8", "Numpad 8", OutputActionType::Key, VK_NUMPAD8},
    {"numpad_9", "Numpad 9", OutputActionType::Key, VK_NUMPAD9},
    {"numpad_decimal", "Numpad . Decimal", OutputActionType::Key, VK_DECIMAL},
    {"numpad_divide", "Numpad / Divide", OutputActionType::Key, VK_DIVIDE},
    {"numpad_multiply", "Numpad * Multiply", OutputActionType::Key, VK_MULTIPLY},
    {"numpad_subtract", "Numpad - Subtract", OutputActionType::Key, VK_SUBTRACT},
    {"numpad_add", "Numpad + Add", OutputActionType::Key, VK_ADD},
    {"numpad_enter", "Numpad Enter", OutputActionType::Key, VK_RETURN},
    {"mouse_left", "Mouse Left", OutputActionType::MouseLeft, 0},
    {"mouse_right", "Mouse Right", OutputActionType::MouseRight, 0},
    {"mouse_middle", "Mouse Middle", OutputActionType::MouseMiddle, 0},
    {"mouse_back", "Mouse Back", OutputActionType::MouseBack, 0},
    {"mouse_forward", "Mouse Forward", OutputActionType::MouseForward, 0},
    {"mouse_wheel_up", "Mouse Wheel Up", OutputActionType::MouseWheelUp, 0},
    {"mouse_wheel_down", "Mouse Wheel Down", OutputActionType::MouseWheelDown, 0},
});

struct Config {
    bool combo_mapper_enabled{false};
    std::array<ComboInput, OUTPUT_DEFINITIONS.size()> left_inputs{};
    std::array<ComboInput, OUTPUT_DEFINITIONS.size()> right_inputs{};
};

std::string trim_copy(std::string value) {
    const auto is_ws = [](unsigned char ch) {
        return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
    };

    while (!value.empty() && is_ws(static_cast<unsigned char>(value.front()))) {
        value.erase(value.begin());
    }

    while (!value.empty() && is_ws(static_cast<unsigned char>(value.back()))) {
        value.pop_back();
    }

    return value;
}

bool parse_bool(const std::string& value) {
    return value == "1" || value == "true" || value == "TRUE" || value == "True";
}

float normalize_axis(const SHORT value) {
    const auto clamped = std::clamp<float>(static_cast<float>(value), -SHORT_MAX_F, SHORT_MAX_F);
    return clamped / SHORT_MAX_F;
}

bool should_use_virtual_key_input(uint16_t vk) {
    switch (vk) {
    case VK_UP:
    case VK_DOWN:
    case VK_LEFT:
    case VK_RIGHT:
    case VK_INSERT:
    case VK_DELETE:
    case VK_HOME:
    case VK_END:
    case VK_PRIOR:
    case VK_NEXT:
        return true;
    default:
        return false;
    }
}

bool is_extended_virtual_key(uint16_t vk) {
    switch (vk) {
    case VK_UP:
    case VK_DOWN:
    case VK_LEFT:
    case VK_RIGHT:
    case VK_INSERT:
    case VK_DELETE:
    case VK_HOME:
    case VK_END:
    case VK_PRIOR:
    case VK_NEXT:
    case VK_RCONTROL:
    case VK_RMENU:
    case VK_DIVIDE:
    case VK_SNAPSHOT:
        return true;
    default:
        return false;
    }
}

void send_keyboard(uint16_t vk, bool down) {
    INPUT input{};
    input.type = INPUT_KEYBOARD;

    if (should_use_virtual_key_input(vk)) {
        input.ki.wVk = vk;
        input.ki.dwFlags = (down ? 0 : KEYEVENTF_KEYUP) | (is_extended_virtual_key(vk) ? KEYEVENTF_EXTENDEDKEY : 0);
        ::SendInput(1, &input, sizeof(INPUT));
        return;
    }

    const UINT scan_with_flags = ::MapVirtualKeyW(vk, MAPVK_VK_TO_VSC_EX);
    const WORD scan = static_cast<WORD>(scan_with_flags & 0xFF);
    const bool is_extended = ((scan_with_flags & 0xFF00) == 0xE000);

    input.ki.wVk = 0;
    input.ki.wScan = scan;
    input.ki.dwFlags = KEYEVENTF_SCANCODE | (down ? 0 : KEYEVENTF_KEYUP) | (is_extended ? KEYEVENTF_EXTENDEDKEY : 0);
    ::SendInput(1, &input, sizeof(INPUT));
}

void send_mouse_button_click(OutputActionType type) {
    DWORD down_flag = 0;
    DWORD up_flag = 0;
    DWORD mouse_data = 0;

    switch (type) {
    case OutputActionType::MouseLeft:
        down_flag = MOUSEEVENTF_LEFTDOWN;
        up_flag = MOUSEEVENTF_LEFTUP;
        break;
    case OutputActionType::MouseRight:
        down_flag = MOUSEEVENTF_RIGHTDOWN;
        up_flag = MOUSEEVENTF_RIGHTUP;
        break;
    case OutputActionType::MouseMiddle:
        down_flag = MOUSEEVENTF_MIDDLEDOWN;
        up_flag = MOUSEEVENTF_MIDDLEUP;
        break;
    case OutputActionType::MouseBack:
        down_flag = MOUSEEVENTF_XDOWN;
        up_flag = MOUSEEVENTF_XUP;
        mouse_data = XBUTTON1;
        break;
    case OutputActionType::MouseForward:
        down_flag = MOUSEEVENTF_XDOWN;
        up_flag = MOUSEEVENTF_XUP;
        mouse_data = XBUTTON2;
        break;
    default:
        return;
    }

    INPUT inputs[2]{};
    inputs[0].type = INPUT_MOUSE;
    inputs[0].mi.dwFlags = down_flag;
    inputs[0].mi.mouseData = mouse_data;
    inputs[1].type = INPUT_MOUSE;
    inputs[1].mi.dwFlags = up_flag;
    inputs[1].mi.mouseData = mouse_data;
    ::SendInput(2, inputs, sizeof(INPUT));
}

void send_mouse_wheel(int wheel_delta) {
    INPUT input{};
    input.type = INPUT_MOUSE;
    input.mi.mouseData = static_cast<DWORD>(wheel_delta);
    input.mi.dwFlags = MOUSEEVENTF_WHEEL;
    ::SendInput(1, &input, sizeof(INPUT));
}

bool is_one_shot_output(OutputActionType type) {
    switch (type) {
    case OutputActionType::Key:
    case OutputActionType::MouseLeft:
    case OutputActionType::MouseRight:
    case OutputActionType::MouseMiddle:
    case OutputActionType::MouseBack:
    case OutputActionType::MouseForward:
    case OutputActionType::MouseWheelUp:
    case OutputActionType::MouseWheelDown:
        return true;
    default:
        return false;
    }
}

ComboInput combo_input_from_label(const std::string& label) {
    static const std::unordered_map<std::string, ComboInput> input_map{
        {"None", ComboInput::None},
        {"LGrip", ComboInput::LGrip},
        {"RGrip", ComboInput::RGrip},
        {"LT", ComboInput::LT},
        {"RT", ComboInput::RT},
        {"A", ComboInput::A},
        {"B", ComboInput::B},
        {"X", ComboInput::X},
        {"Y", ComboInput::Y},
        {"L3", ComboInput::L3},
        {"R3", ComboInput::R3},
        {"RStick Up", ComboInput::RStickUp},
        {"RStick Down", ComboInput::RStickDown},
        {"RStick Left", ComboInput::RStickLeft},
        {"RStick Right", ComboInput::RStickRight},
        {"LStick Up", ComboInput::LStickUp},
        {"LStick Down", ComboInput::LStickDown},
        {"LStick Left", ComboInput::LStickLeft},
        {"LStick Right", ComboInput::LStickRight},
    };

    const auto it = input_map.find(label);
    if (it != input_map.end()) {
        return it->second;
    }

    return ComboInput::None;
}

const char* combo_input_to_label(ComboInput input) {
    switch (input) {
    case ComboInput::None: return "None";
    case ComboInput::LGrip: return "LGrip";
    case ComboInput::RGrip: return "RGrip";
    case ComboInput::LT: return "LT";
    case ComboInput::RT: return "RT";
    case ComboInput::A: return "A";
    case ComboInput::B: return "B";
    case ComboInput::X: return "X";
    case ComboInput::Y: return "Y";
    case ComboInput::L3: return "L3";
    case ComboInput::R3: return "R3";
    case ComboInput::RStickUp: return "RStick Up";
    case ComboInput::RStickDown: return "RStick Down";
    case ComboInput::RStickLeft: return "RStick Left";
    case ComboInput::RStickRight: return "RStick Right";
    case ComboInput::LStickUp: return "LStick Up";
    case ComboInput::LStickDown: return "LStick Down";
    case ComboInput::LStickLeft: return "LStick Left";
    case ComboInput::LStickRight: return "LStick Right";
    }

    return "None";
}

class CustomComboMapperPlugin final : public uevr::Plugin {
public:
    void on_initialize() override {
        std::scoped_lock lock{m_state_mutex};
        m_config = default_config();
        m_key_latched.fill(false);
        m_prev_input_states.fill(false);
        m_input_press_order.fill(0);
        m_press_sequence = 0;
        load_config_from_disk_locked();
        m_pending_lua_sync = true;
    }

    void on_custom_event(const char* event_name, const char* event_data) override {
        if (event_name == nullptr) {
            return;
        }

        const std::string_view name{event_name};
        if (name == "CustomCombo.RequestConfig") {
            std::scoped_lock lock{m_state_mutex};
            m_pending_lua_sync = true;
            return;
        }

        if (name == "CustomCombo.Reset") {
            std::scoped_lock lock{m_state_mutex};
            const bool enabled = m_config.combo_mapper_enabled;
            m_config = default_config();
            m_config.combo_mapper_enabled = enabled;
            m_key_latched.fill(false);
            m_prev_input_states.fill(false);
            m_input_press_order.fill(0);
            m_press_sequence = 0;
            save_config_to_disk_locked();
            m_pending_lua_sync = true;
            return;
        }

        if (name != "CustomCombo.Sync" || event_data == nullptr) {
            return;
        }

        Config next = m_config;
        std::istringstream stream{event_data};
        std::string line;

        while (std::getline(stream, line)) {
            line = trim_copy(line);
            if (line.empty()) {
                continue;
            }

            const auto eq = line.find('=');
            if (eq == std::string::npos) {
                continue;
            }

            const std::string key = trim_copy(line.substr(0, eq));
            const std::string value = trim_copy(line.substr(eq + 1));

            if (key == "combo_mapper_enabled") {
                next.combo_mapper_enabled = parse_bool(value);
                continue;
            }

            for (size_t i = 0; i < OUTPUT_DEFINITIONS.size(); ++i) {
                const std::string left_key = std::string{"combo_"} + OUTPUT_DEFINITIONS[i].key + "_left";
                const std::string right_key = std::string{"combo_"} + OUTPUT_DEFINITIONS[i].key + "_right";
                if (key == left_key) {
                    next.left_inputs[i] = combo_input_from_label(value);
                    break;
                }

                if (key == right_key) {
                    next.right_inputs[i] = combo_input_from_label(value);
                    break;
                }
            }
        }

        std::scoped_lock lock{m_state_mutex};
        m_config = next;
        save_config_to_disk_locked();
        m_pending_lua_sync = true;
    }

    void on_xinput_get_state(uint32_t* retval, uint32_t user_index, XINPUT_STATE* state) override {
        (void)retval;
        (void)user_index;

        if (state == nullptr) {
            return;
        }

        std::scoped_lock lock{m_state_mutex};
        if (!m_config.combo_mapper_enabled) {
            m_key_latched.fill(false);
            m_prev_input_states.fill(false);
            m_input_press_order.fill(0);
            return;
        }

        auto& gamepad = state->Gamepad;
        const float left_x = normalize_axis(gamepad.sThumbLX);
        const float left_y = normalize_axis(gamepad.sThumbLY);
        const float right_x = normalize_axis(gamepad.sThumbRX);
        const float right_y = normalize_axis(gamepad.sThumbRY);
        const auto current_input_states = sample_input_states(gamepad, left_x, left_y, right_x, right_y);

        for (size_t i = 0; i < COMBO_INPUT_COUNT; ++i) {
            if (current_input_states[i] && !m_prev_input_states[i]) {
                m_input_press_order[i] = ++m_press_sequence;
            }
        }

        WORD simulated_buttons = 0;
        bool left_trigger = false;
        bool right_trigger = false;
        std::array<bool, COMBO_INPUT_COUNT> suppressed_inputs{};

        for (size_t i = 0; i < OUTPUT_DEFINITIONS.size(); ++i) {
            const ComboInput left_input = m_config.left_inputs[i];
            const ComboInput right_input = m_config.right_inputs[i];

            if (left_input == ComboInput::None && right_input == ComboInput::None) {
                m_key_latched[i] = false;
                continue;
            }

            const bool left_pressed = is_input_pressed(gamepad, left_x, left_y, right_x, right_y, left_input);
            const bool right_pressed = is_input_pressed(gamepad, left_x, left_y, right_x, right_y, right_input);
            const bool combo_active = is_combo_active(left_pressed, right_pressed, left_input, right_input);

            if (is_one_shot_output(OUTPUT_DEFINITIONS[i].type)) {
                if (combo_active && !m_key_latched[i]) {
                    apply_output(OUTPUT_DEFINITIONS[i], simulated_buttons, left_trigger, right_trigger);
                    m_key_latched[i] = true;
                } else if (!combo_active) {
                    m_key_latched[i] = false;
                }
                continue;
            }

            if (!combo_active) {
                continue;
            }

            const ComboInput suppressed_input = choose_suppressed_input(left_input, right_input);
            if (suppressed_input != ComboInput::None) {
                suppressed_inputs[static_cast<size_t>(suppressed_input)] = true;
            }
            apply_output(OUTPUT_DEFINITIONS[i], simulated_buttons, left_trigger, right_trigger);
        }

        for (size_t i = 0; i < COMBO_INPUT_COUNT; ++i) {
            if (suppressed_inputs[i]) {
                suppress_input(gamepad, static_cast<ComboInput>(i));
            }
        }

        gamepad.wButtons = static_cast<WORD>(gamepad.wButtons | simulated_buttons);
        if (left_trigger) {
            gamepad.bLeftTrigger = 255;
        }
        if (right_trigger) {
            gamepad.bRightTrigger = 255;
        }

        m_prev_input_states = current_input_states;
    }

    void on_pre_engine_tick(uevr::API::UGameEngine* engine, float delta) override {
        (void)engine;
        (void)delta;

        std::string payload{};
        bool should_dispatch = false;
        {
            std::scoped_lock lock{m_state_mutex};
            if (!m_pending_lua_sync) {
                return;
            }

            payload = build_config_payload_locked();
            m_pending_lua_sync = false;
            should_dispatch = true;
        }

        if (should_dispatch) {
            uevr::API::get()->dispatch_lua_event(LUA_CONFIG_EVENT, payload);
        }
    }

private:
    static Config default_config() {
        Config config{};
        config.left_inputs.fill(ComboInput::None);
        config.right_inputs.fill(ComboInput::None);

        config.left_inputs[0] = ComboInput::LGrip;
        config.right_inputs[0] = ComboInput::RStickUp;
        config.left_inputs[1] = ComboInput::LGrip;
        config.right_inputs[1] = ComboInput::RStickDown;
        config.left_inputs[2] = ComboInput::LGrip;
        config.right_inputs[2] = ComboInput::RStickLeft;
        config.left_inputs[3] = ComboInput::LGrip;
        config.right_inputs[3] = ComboInput::RStickRight;

        return config;
    }

    std::filesystem::path get_config_path() const {
        const auto persistent_dir = uevr::API::get()->get_persistent_dir();
        if (persistent_dir.empty()) {
            return {};
        }

        auto profile_dir = persistent_dir;
        if (persistent_dir.filename() == L"data") {
            profile_dir = persistent_dir.parent_path();
        }

        if (profile_dir.empty()) {
            return {};
        }

        return profile_dir / std::filesystem::path{CONFIG_RELATIVE_PATH};
    }

    std::string build_config_payload_locked() const {
        std::ostringstream lines;
        lines << "combo_mapper_enabled=" << (m_config.combo_mapper_enabled ? "1" : "0");

        for (size_t i = 0; i < OUTPUT_DEFINITIONS.size(); ++i) {
            lines << "\ncombo_" << OUTPUT_DEFINITIONS[i].key << "_left=" << combo_input_to_label(m_config.left_inputs[i]);
            lines << "\ncombo_" << OUTPUT_DEFINITIONS[i].key << "_right=" << combo_input_to_label(m_config.right_inputs[i]);
        }

        return lines.str();
    }

    void save_config_to_disk_locked() {
        const auto config_path = get_config_path();
        if (config_path.empty()) {
            return;
        }

        std::error_code ec{};
        std::filesystem::create_directories(config_path.parent_path(), ec);

        std::ofstream file{config_path, std::ios::binary | std::ios::trunc};
        if (!file) {
            return;
        }

        file << build_config_payload_locked();
    }

    void load_config_from_disk_locked() {
        const auto config_path = get_config_path();
        if (config_path.empty() || !std::filesystem::exists(config_path)) {
            return;
        }

        std::ifstream file{config_path, std::ios::binary};
        if (!file) {
            return;
        }

        std::ostringstream buffer;
        buffer << file.rdbuf();
        const auto payload = buffer.str();
        if (payload.empty()) {
            return;
        }

        std::istringstream stream{payload};
        std::string line;
        while (std::getline(stream, line)) {
            line = trim_copy(line);
            if (line.empty()) {
                continue;
            }

            const auto eq = line.find('=');
            if (eq == std::string::npos) {
                continue;
            }

            const std::string key = trim_copy(line.substr(0, eq));
            const std::string value = trim_copy(line.substr(eq + 1));

            if (key == "combo_mapper_enabled") {
                m_config.combo_mapper_enabled = parse_bool(value);
                continue;
            }

            for (size_t i = 0; i < OUTPUT_DEFINITIONS.size(); ++i) {
                const std::string left_key = std::string{"combo_"} + OUTPUT_DEFINITIONS[i].key + "_left";
                const std::string right_key = std::string{"combo_"} + OUTPUT_DEFINITIONS[i].key + "_right";
                if (key == left_key) {
                    m_config.left_inputs[i] = combo_input_from_label(value);
                    break;
                }

                if (key == right_key) {
                    m_config.right_inputs[i] = combo_input_from_label(value);
                    break;
                }
            }
        }
    }

    static bool is_input_pressed(const XINPUT_GAMEPAD& gamepad, float lx, float ly, float rx, float ry, ComboInput input) {
        switch (input) {
        case ComboInput::None: return false;
        case ComboInput::LGrip: return (gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0;
        case ComboInput::RGrip: return (gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
        case ComboInput::LT: return gamepad.bLeftTrigger > TRIGGER_THRESHOLD;
        case ComboInput::RT: return gamepad.bRightTrigger > TRIGGER_THRESHOLD;
        case ComboInput::A: return (gamepad.wButtons & XINPUT_GAMEPAD_A) != 0;
        case ComboInput::B: return (gamepad.wButtons & XINPUT_GAMEPAD_X) != 0;
        case ComboInput::X: return (gamepad.wButtons & XINPUT_GAMEPAD_B) != 0;
        case ComboInput::Y: return (gamepad.wButtons & XINPUT_GAMEPAD_Y) != 0;
        case ComboInput::L3: return (gamepad.wButtons & XINPUT_GAMEPAD_LEFT_THUMB) != 0;
        case ComboInput::R3: return (gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) != 0;
        case ComboInput::RStickUp: return ry > AXIS_ACTIVATION_THRESHOLD;
        case ComboInput::RStickDown: return ry < -AXIS_ACTIVATION_THRESHOLD;
        case ComboInput::RStickLeft: return rx < -AXIS_ACTIVATION_THRESHOLD;
        case ComboInput::RStickRight: return rx > AXIS_ACTIVATION_THRESHOLD;
        case ComboInput::LStickUp: return ly > AXIS_ACTIVATION_THRESHOLD;
        case ComboInput::LStickDown: return ly < -AXIS_ACTIVATION_THRESHOLD;
        case ComboInput::LStickLeft: return lx < -AXIS_ACTIVATION_THRESHOLD;
        case ComboInput::LStickRight: return lx > AXIS_ACTIVATION_THRESHOLD;
        }

        return false;
    }

    static std::array<bool, COMBO_INPUT_COUNT> sample_input_states(const XINPUT_GAMEPAD& gamepad, float lx, float ly, float rx, float ry) {
        std::array<bool, COMBO_INPUT_COUNT> states{};
        for (size_t i = 0; i < COMBO_INPUT_COUNT; ++i) {
            states[i] = is_input_pressed(gamepad, lx, ly, rx, ry, static_cast<ComboInput>(i));
        }
        return states;
    }

    static bool is_combo_active(bool left_pressed, bool right_pressed, ComboInput left_input, ComboInput right_input) {
        if (left_input == ComboInput::None && right_input == ComboInput::None) {
            return false;
        }

        if (left_input == ComboInput::None) {
            return right_pressed;
        }

        if (right_input == ComboInput::None) {
            return left_pressed;
        }

        return left_pressed && right_pressed;
    }

    ComboInput choose_suppressed_input(ComboInput left_input, ComboInput right_input) const {
        if (left_input == ComboInput::None) {
            return right_input;
        }

        if (right_input == ComboInput::None) {
            return left_input;
        }

        const auto left_index = static_cast<size_t>(left_input);
        const auto right_index = static_cast<size_t>(right_input);
        if (left_index >= COMBO_INPUT_COUNT || right_index >= COMBO_INPUT_COUNT) {
            return ComboInput::None;
        }

        const auto left_order = m_input_press_order[left_index];
        const auto right_order = m_input_press_order[right_index];
        if (left_order == 0 && right_order == 0) {
            return ComboInput::None;
        }

        if (left_order > right_order) {
            return left_input;
        }

        if (right_order > left_order) {
            return right_input;
        }

        return ComboInput::None;
    }

    static void suppress_input(XINPUT_GAMEPAD& gamepad, ComboInput input) {
        switch (input) {
        case ComboInput::None:
            return;
        case ComboInput::LGrip:
            gamepad.wButtons = static_cast<WORD>(gamepad.wButtons & ~XINPUT_GAMEPAD_LEFT_SHOULDER);
            return;
        case ComboInput::RGrip:
            gamepad.wButtons = static_cast<WORD>(gamepad.wButtons & ~XINPUT_GAMEPAD_RIGHT_SHOULDER);
            return;
        case ComboInput::LT:
            gamepad.bLeftTrigger = 0;
            return;
        case ComboInput::RT:
            gamepad.bRightTrigger = 0;
            return;
        case ComboInput::A:
            gamepad.wButtons = static_cast<WORD>(gamepad.wButtons & ~XINPUT_GAMEPAD_A);
            return;
        case ComboInput::B:
            gamepad.wButtons = static_cast<WORD>(gamepad.wButtons & ~XINPUT_GAMEPAD_X);
            return;
        case ComboInput::X:
            gamepad.wButtons = static_cast<WORD>(gamepad.wButtons & ~XINPUT_GAMEPAD_B);
            return;
        case ComboInput::Y:
            gamepad.wButtons = static_cast<WORD>(gamepad.wButtons & ~XINPUT_GAMEPAD_Y);
            return;
        case ComboInput::L3:
            gamepad.wButtons = static_cast<WORD>(gamepad.wButtons & ~XINPUT_GAMEPAD_LEFT_THUMB);
            return;
        case ComboInput::R3:
            gamepad.wButtons = static_cast<WORD>(gamepad.wButtons & ~XINPUT_GAMEPAD_RIGHT_THUMB);
            return;
        case ComboInput::RStickUp:
        case ComboInput::RStickDown:
        case ComboInput::RStickLeft:
        case ComboInput::RStickRight:
            gamepad.sThumbRX = 0;
            gamepad.sThumbRY = 0;
            return;
        case ComboInput::LStickUp:
        case ComboInput::LStickDown:
        case ComboInput::LStickLeft:
        case ComboInput::LStickRight:
            gamepad.sThumbLX = 0;
            gamepad.sThumbLY = 0;
            return;
        }
    }

    static void apply_output(const OutputDefinition& output, WORD& simulated_buttons, bool& left_trigger, bool& right_trigger) {
        switch (output.type) {
        case OutputActionType::GamepadButton:
            simulated_buttons = static_cast<WORD>(simulated_buttons | output.value);
            return;
        case OutputActionType::GamepadLeftTrigger:
            left_trigger = true;
            return;
        case OutputActionType::GamepadRightTrigger:
            right_trigger = true;
            return;
        case OutputActionType::Key:
            send_keyboard(output.value, true);
            send_keyboard(output.value, false);
            return;
        case OutputActionType::MouseLeft:
        case OutputActionType::MouseRight:
        case OutputActionType::MouseMiddle:
        case OutputActionType::MouseBack:
        case OutputActionType::MouseForward:
            send_mouse_button_click(output.type);
            return;
        case OutputActionType::MouseWheelUp:
            send_mouse_wheel(WHEEL_DELTA);
            return;
        case OutputActionType::MouseWheelDown:
            send_mouse_wheel(-WHEEL_DELTA);
            return;
        }
    }

    std::mutex m_state_mutex;
    Config m_config{};
    std::array<bool, OUTPUT_DEFINITIONS.size()> m_key_latched{};
    std::array<bool, COMBO_INPUT_COUNT> m_prev_input_states{};
    std::array<uint64_t, COMBO_INPUT_COUNT> m_input_press_order{};
    uint64_t m_press_sequence{0};
    bool m_pending_lua_sync{false};
};
}

static CustomComboMapperPlugin g_plugin{};
