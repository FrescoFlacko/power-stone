/* effect object spawn/tick pairs (obj_create class 5/6/1/3 + tick); consecutive rows are one module game_fx (0c040550-0c040a84) */

int fx_fade_core_boss_random_shards(int);
int fx_fade_sparks_boss_random_shards(int);
int obj_destroy(int);

int fx_tick_boss_random_shards(int a4)
{
    register int t0;
    register int t1;

    t0 = fx_fade_core_boss_random_shards(a4);
    t1 = fx_fade_sparks_boss_random_shards(a4);
    if ((signed char)(t0 + t1) == 0) {
        return obj_destroy(a4);
    }
    return t1;
}
