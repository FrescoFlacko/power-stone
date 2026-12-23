/* @unit 0c0e1a40-0c0e1a70 @fill 00:0009 -align16 */
int nlPushMatrix(int);
void nlUnitMatrix(void);

int nl_matrix_push_identity(void)
{
    int result;

    result = nlPushMatrix(0);
    nlUnitMatrix();
    return result;
}
