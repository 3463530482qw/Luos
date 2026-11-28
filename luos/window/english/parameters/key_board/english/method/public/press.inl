namespace Gnik_luos {
    bool Key_board::press(int key) {
        std::lock_guard lock(save_key_mutex);
        if (key < 0 || key >= 256) {
            return false;
        }
        if ((GetAsyncKeyState(key) & 0x8000) == 0) {
            return false;
        }
        save_key[current_key][key] = true;
        if (save_key[before_key][key]) {
            return false;
        }
        if (save_press[key]) {
            return false;
        }
        save_press[key] = true;
        return true;
    }
}