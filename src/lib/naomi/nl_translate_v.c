/* @unit 0c0e2120-0c0e2160 @fill nop -align16 */
int nlTranslate(float, float, float);
int nl_matrix_translate_negated_vector(const float *a4);
int nlTranslateV(const float *a4);

int nl_matrix_translate_negated_vector(const float *a4)
{
    return nlTranslate((-(a4[0])), (-(a4[1])), (-(a4[2])));
}

int nlTranslateV(const float *a4)
{
    return nlTranslate((a4[0]), (a4[1]), (a4[2]));
}
