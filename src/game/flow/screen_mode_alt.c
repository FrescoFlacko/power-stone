/* game mode function (unidentified) (0c0d57a4-0c0d5bc0) */

int dbg_print_entry_flag_bits(int);

int dbg_print_entry_flags_both(void)
{
    dbg_print_entry_flag_bits(0x0);
    return dbg_print_entry_flag_bits(0x1);
}
