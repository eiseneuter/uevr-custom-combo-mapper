local EVENT_NAME = "CustomCombo.Sync"

local gamepad_output_keys = {
    "dpad_up",
    "dpad_down",
    "dpad_left",
    "dpad_right",
    "back_select",
    "menu",
    "a",
    "b",
    "x",
    "y",
    "lb",
    "rb",
    "lt",
    "rt",
    "l3",
    "r3",
}

local keyboard_output_keys = {
    "space",
    "enter",
    "escape",
    "tab",
    "backspace",
    "left_shift",
    "right_shift",
    "left_ctrl",
    "right_ctrl",
    "left_alt",
    "right_alt",
    "caps_lock",
    "key_a",
    "key_b",
    "key_c",
    "key_d",
    "key_e",
    "key_f",
    "key_g",
    "key_h",
    "key_i",
    "key_j",
    "key_k",
    "key_l",
    "key_m",
    "key_n",
    "key_o",
    "key_p",
    "key_q",
    "key_r",
    "key_s",
    "key_t",
    "key_u",
    "key_v",
    "key_w",
    "key_x",
    "key_y",
    "key_z",
    "digit_0",
    "digit_1",
    "digit_2",
    "digit_3",
    "digit_4",
    "digit_5",
    "digit_6",
    "digit_7",
    "digit_8",
    "digit_9",
    "minus",
    "equals",
    "plus",
    "caret",
    "semicolon",
    "apostrophe",
    "grave",
    "comma",
    "period",
    "slash",
    "insert",
    "delete",
    "home",
    "end",
    "page_up",
    "page_down",
    "up_arrow",
    "down_arrow",
    "left_arrow",
    "right_arrow",
    "f1",
    "f2",
    "f3",
    "f4",
    "f5",
    "f6",
    "f7",
    "f8",
    "f9",
    "f10",
    "f11",
    "f12",
    "print_screen",
    "scroll_lock",
    "pause",
    "numpad_0",
    "numpad_1",
    "numpad_2",
    "numpad_3",
    "numpad_4",
    "numpad_5",
    "numpad_6",
    "numpad_7",
    "numpad_8",
    "numpad_9",
    "numpad_decimal",
    "numpad_divide",
    "numpad_multiply",
    "numpad_subtract",
    "numpad_add",
    "numpad_enter",
}

local mouse_output_keys = {
    "mouse_left",
    "mouse_right",
    "mouse_middle",
    "mouse_back",
    "mouse_forward",
    "mouse_wheel_up",
    "mouse_wheel_down",
}

local output_keys = {}
for _, key in ipairs(gamepad_output_keys) do
    output_keys[#output_keys + 1] = key
end
for _, key in ipairs(keyboard_output_keys) do
    output_keys[#output_keys + 1] = key
end
for _, key in ipairs(mouse_output_keys) do
    output_keys[#output_keys + 1] = key
end

local output_labels = {
    dpad_up = "DPad Up",
    dpad_down = "DPad Down",
    dpad_left = "DPad Left",
    dpad_right = "DPad Right",
    back_select = "Back/Select",
    menu = "Menu",
    a = "A",
    b = "B",
    x = "X",
    y = "Y",
    lb = "LB",
    rb = "RB",
    lt = "LT",
    rt = "RT",
    l3 = "L3",
    r3 = "R3",
    space = "Space",
    enter = "Enter",
    escape = "Escape",
    tab = "Tab",
    backspace = "Backspace",
    left_shift = "Left Shift",
    right_shift = "Right Shift",
    left_ctrl = "Left Ctrl",
    right_ctrl = "Right Ctrl",
    left_alt = "Left Alt",
    right_alt = "Right Alt",
    caps_lock = "Caps Lock",
    key_a = "A",
    key_b = "B",
    key_c = "C",
    key_d = "D",
    key_e = "E",
    key_f = "F",
    key_g = "G",
    key_h = "H",
    key_i = "I",
    key_j = "J",
    key_k = "K",
    key_l = "L",
    key_m = "M",
    key_n = "N",
    key_o = "O",
    key_p = "P",
    key_q = "Q",
    key_r = "R",
    key_s = "S",
    key_t = "T",
    key_u = "U",
    key_v = "V",
    key_w = "W",
    key_x = "X",
    key_y = "Y",
    key_z = "Z",
    digit_0 = "0",
    digit_1 = "1",
    digit_2 = "2",
    digit_3 = "3",
    digit_4 = "4",
    digit_5 = "5",
    digit_6 = "6",
    digit_7 = "7",
    digit_8 = "8",
    digit_9 = "9",
    minus = "- Minus",
    equals = "= Equals",
    plus = "+ Plus",
    caret = "^ Caret",
    semicolon = "; Semicolon",
    apostrophe = "' Apostrophe",
    grave = "` Grave",
    comma = ", Comma",
    period = ". Period",
    slash = "/ Slash",
    insert = "Insert",
    delete = "Delete",
    home = "Home",
    ["end"] = "End",
    page_up = "Page Up",
    page_down = "Page Down",
    up_arrow = "Up Arrow",
    down_arrow = "Down Arrow",
    left_arrow = "Left Arrow",
    right_arrow = "Right Arrow",
    f1 = "F1",
    f2 = "F2",
    f3 = "F3",
    f4 = "F4",
    f5 = "F5",
    f6 = "F6",
    f7 = "F7",
    f8 = "F8",
    f9 = "F9",
    f10 = "F10",
    f11 = "F11",
    f12 = "F12",
    print_screen = "Print Screen",
    scroll_lock = "Scroll Lock",
    pause = "Pause",
    numpad_0 = "Numpad 0",
    numpad_1 = "Numpad 1",
    numpad_2 = "Numpad 2",
    numpad_3 = "Numpad 3",
    numpad_4 = "Numpad 4",
    numpad_5 = "Numpad 5",
    numpad_6 = "Numpad 6",
    numpad_7 = "Numpad 7",
    numpad_8 = "Numpad 8",
    numpad_9 = "Numpad 9",
    numpad_decimal = "Numpad . Decimal",
    numpad_divide = "Numpad / Divide",
    numpad_multiply = "Numpad * Multiply",
    numpad_subtract = "Numpad - Subtract",
    numpad_add = "Numpad + Add",
    numpad_enter = "Numpad Enter",
    mouse_left = "Mouse Left",
    mouse_right = "Mouse Right",
    mouse_middle = "Mouse Middle",
    mouse_back = "Mouse Back",
    mouse_forward = "Mouse Forward",
    mouse_wheel_up = "Mouse Wheel Up",
    mouse_wheel_down = "Mouse Wheel Down",
}

local combo_choices = {
    "None",
    "LGrip",
    "RGrip",
    "LT",
    "RT",
    "A",
    "B",
    "X",
    "Y",
    "L3",
    "R3",
    "RStick Up",
    "RStick Down",
    "RStick Left",
    "RStick Right",
    "LStick Up",
    "LStick Down",
    "LStick Left",
    "LStick Right",
}

local config = {
    combo_mapper_enabled = false,
    combo_left = {},
    combo_right = {},
}

for _, key in ipairs(output_keys) do
    config.combo_left[key] = 1
    config.combo_right[key] = 1
end

config.combo_left.dpad_up = 2
config.combo_right.dpad_up = 12
config.combo_left.dpad_down = 2
config.combo_right.dpad_down = 13
config.combo_left.dpad_left = 2
config.combo_right.dpad_left = 14
config.combo_left.dpad_right = 2
config.combo_right.dpad_right = 15

local function trim(value)
    if value == nil then
        return ""
    end

    return (value:gsub("^%s+", ""):gsub("%s+$", ""))
end

local function parse_bool(value)
    return value == "1" or value == "true" or value == "TRUE" or value == "True"
end

local function draw_help_marker(text)
    if imgui.same_line == nil or imgui.is_item_hovered == nil then
        return
    end

    imgui.same_line()
    if imgui.text_disabled ~= nil then
        imgui.text_disabled("(?)")
    else
        imgui.text("(?)")
    end

    if imgui.is_item_hovered() then
        if imgui.set_tooltip ~= nil then
            imgui.set_tooltip(text)
        elseif imgui.begin_tooltip ~= nil and imgui.end_tooltip ~= nil then
            imgui.begin_tooltip()
            if imgui.text_wrapped ~= nil then
                imgui.text_wrapped(text)
            else
                imgui.text(text)
            end
            imgui.end_tooltip()
        end
    end
end

local function draw_section_heading(label, tooltip)
    imgui.text(label)
    if tooltip ~= nil and tooltip ~= "" then
        draw_help_marker(tooltip)
    end
end

local function apply_default_combos(preserve_enabled)
    local enabled = config.combo_mapper_enabled

    for _, key in ipairs(output_keys) do
        config.combo_left[key] = 1
        config.combo_right[key] = 1
    end

    config.combo_left.dpad_up = 2
    config.combo_right.dpad_up = 12
    config.combo_left.dpad_down = 2
    config.combo_right.dpad_down = 13
    config.combo_left.dpad_left = 2
    config.combo_right.dpad_left = 14
    config.combo_left.dpad_right = 2
    config.combo_right.dpad_right = 15

    if preserve_enabled then
        config.combo_mapper_enabled = enabled
    else
        config.combo_mapper_enabled = false
    end
end

local function begin_combo_width()
    if imgui.push_item_width ~= nil then
        local width = 140.0
        if imgui.get_content_region_avail ~= nil then
            local avail = imgui.get_content_region_avail()
            if avail ~= nil and avail.x ~= nil then
                width = math.max(100.0, (avail.x - 40.0) * 0.5)
            end
        end
        imgui.push_item_width(width)
        return true
    end
    return false
end

local function end_combo_width(pushed)
    if pushed and imgui.pop_item_width ~= nil then
        imgui.pop_item_width()
    end
end

local function build_config_lines()
    local lines = {
        "combo_mapper_enabled=" .. (config.combo_mapper_enabled and "1" or "0"),
    }

    for _, key in ipairs(output_keys) do
        lines[#lines + 1] = "combo_" .. key .. "_left=" .. (combo_choices[config.combo_left[key] or 1] or "None")
        lines[#lines + 1] = "combo_" .. key .. "_right=" .. (combo_choices[config.combo_right[key] or 1] or "None")
    end

    return lines
end

local function apply_config_payload(raw)
    if raw == nil or raw == "" then
        return
    end

    for line in raw:gmatch("[^\r\n]+") do
        local eq = line:find("=", 1, true)
        if eq ~= nil then
            local key = trim(line:sub(1, eq - 1))
            local value = trim(line:sub(eq + 1))

            if key == "combo_mapper_enabled" then
                config.combo_mapper_enabled = parse_bool(value)
            elseif key:sub(1, 6) == "combo_" then
                local suffix = key:sub(7)
                local target, side = suffix:match("([%w_]+)_([a-z]+)")
                if target ~= nil and side ~= nil then
                    for i, entry in ipairs(combo_choices) do
                        if entry == value then
                            if side == "left" then
                                config.combo_left[target] = i
                            elseif side == "right" then
                                config.combo_right[target] = i
                            end
                            break
                        end
                    end
                end
            end
        end
    end
end

local function load_config()
end

local function save_config()
    return true
end

local function dispatch_config()
    local payload = table.concat(build_config_lines(), "\n")
    uevr.api:dispatch_custom_event(EVENT_NAME, payload)
end

local function persist_and_dispatch()
    save_config()
    dispatch_config()
end

local function clear_duplicate_combos(active_key)
    local active_left = config.combo_left[active_key] or 1
    local active_right = config.combo_right[active_key] or 1

    if active_left == 1 and active_right == 1 then
        return
    end

    for _, other_key in ipairs(output_keys) do
        if other_key ~= active_key then
            local other_left = config.combo_left[other_key] or 1
            local other_right = config.combo_right[other_key] or 1

            local same_order = other_left == active_left and other_right == active_right
            local swapped_order = other_left == active_right and other_right == active_left
            if same_order or swapped_order then
                config.combo_left[other_key] = 1
                config.combo_right[other_key] = 1
            end
        end
    end
end

local function draw_output_row(key)
    local left_idx = config.combo_left[key] or 1
    local right_idx = config.combo_right[key] or 1

    local left_pushed = begin_combo_width()
    local changed_left, new_left = imgui.combo("##combo_left_" .. key, left_idx, combo_choices)
    end_combo_width(left_pushed)

    imgui.same_line()
    imgui.text("+")
    imgui.same_line()

    local right_pushed = begin_combo_width()
    local changed_right, new_right = imgui.combo("##combo_right_" .. key, right_idx, combo_choices)
    end_combo_width(right_pushed)

    imgui.same_line()
    imgui.text(output_labels[key] or key)

    local did_change = false
    if changed_left and combo_choices[new_left] ~= nil then
        config.combo_left[key] = new_left
        did_change = true
    end
    if changed_right and combo_choices[new_right] ~= nil then
        config.combo_right[key] = new_right
        did_change = true
    end

    if did_change then
        clear_duplicate_combos(key)
        persist_and_dispatch()
    end
end

load_config()

uevr.sdk.callbacks.on_lua_event(function(event_name, event_data)
    if event_name ~= "CustomCombo.Config" then
        return
    end

    apply_config_payload(event_data)
end)

uevr.sdk.callbacks.on_draw_ui(function()
    imgui.text("Custom Combo Mapper")
    imgui.text("Set Touch Controller combinations to trigger gamepad, keyboard and mouse buttons.")

    local changed_enabled, new_enabled = imgui.checkbox("Enable##custom_combo_mapper", config.combo_mapper_enabled)
    draw_help_marker("If you want only one button to trigger an event, just leave the other entry on 'None'")
    if changed_enabled then
        config.combo_mapper_enabled = new_enabled
        persist_and_dispatch()
    end

    if imgui.button("Reset##custom_combo_mapper") then
        apply_default_combos(true)
        persist_and_dispatch()
    end

    draw_section_heading("Gamepad Buttons", "Select Touch Controller Buttons from drop down menus: B=B / X=X")
    for _, key in ipairs(gamepad_output_keys) do
        draw_output_row(key)
    end

    draw_section_heading("Keyboard Buttons", "Select Touch Controller Buttons from drop down menus: B=B / X=X")
    for _, key in ipairs(keyboard_output_keys) do
        draw_output_row(key)
    end

    draw_section_heading("Mouse Buttons", "Select Touch Controller Buttons from drop down menus: B=B / X=X")
    for _, key in ipairs(mouse_output_keys) do
        draw_output_row(key)
    end

    imgui.separator()
end)

uevr.api:dispatch_custom_event("CustomCombo.RequestConfig", "")

uevr.sdk.callbacks.on_script_reset(function()
    uevr.api:dispatch_custom_event("CustomCombo.RequestConfig", "")
end)
