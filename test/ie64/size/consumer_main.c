#include <sh4zam/shz_sh4zam.h>

float size_transform(shz_vec4_t vector);

int main(void)
{
    shz_vec4_t vector = shz_vec4_init(2.0f, 3.0f, 4.0f, 1.0f);
    return size_transform(vector) == 1.0f ? 0 : 1;
}
