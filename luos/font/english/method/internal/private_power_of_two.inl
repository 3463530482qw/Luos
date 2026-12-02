namespace Gnik_luos {
    int Font::private_power_of_two(int value) {
        int side = 2;
        while (side < value) {
            side *= 2;
        }
        return side;
    }
}
