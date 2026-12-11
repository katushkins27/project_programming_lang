#include "mixer.h"

void mix_buffers(int16_t *dest, const int16_t *src1, const int16_t *src2, int num_samples, float mix1, float mix2) {
    for (int i = 0; i < num_samples; i++) {
        // Складываем с учетом коэффициентов громкости дорожек
        float mixed = ((float)src1[i] * mix1) + ((float)src2[i] * mix2);
        if (mixed > 32767.0f) {
            mixed = 32767.0f;
        } else if (mixed < -32768.0f) {
            mixed = -32768.0f;
        }

        dest[i] = (int16_t)mixed;
    }
}