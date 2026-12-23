/* @unit 0c0f27c4-0c0f2808 @fill EE */
void kdSetGunTrigger(int trigger);
void kdSetGunCallback(void *callback);

void pdGunSetTrigger(int trigger)
{
    switch (trigger) {
    case 0:
        kdSetGunTrigger(0);
        break;
    case 6:
        kdSetGunTrigger(1);
        break;
    case 12:
        kdSetGunTrigger(2);
        break;
    case 18:
        kdSetGunTrigger(3);
        break;
    }
}

void pd_gun_forward_callback(void *callback)
{
    kdSetGunCallback(callback);
}
