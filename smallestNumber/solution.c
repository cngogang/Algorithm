int smallestNumber(int n) {

    char after_msb = 0;
    for (register char i = 31; i >= 0; --i) {
        if ((n >> i) & 1)
            after_msb = 1;
        if (after_msb)
            {
                n |= (1 << i);
            }
    }
    return (n);
}