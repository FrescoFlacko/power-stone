/* @unit 0c0e22e0-0c0e2320 @fill 00 */
/* Resize a vector to a given length; returns the original length. */
extern float math_vec3_length_fpu(const float *vector);

float math_vec3_resize(float *output, const float *vector, float length)
{
    float original_length = math_vec3_length_fpu(vector);
    float scale = length / original_length;

    output[0] = vector[0] * scale;
    output[1] = vector[1] * scale;
    output[2] = vector[2] * scale;
    return original_length;
}
