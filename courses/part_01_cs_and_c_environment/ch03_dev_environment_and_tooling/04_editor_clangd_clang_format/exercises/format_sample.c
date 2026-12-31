#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct sensor_batch {
    const char *label;
    const double *readings;
    size_t count;
};

static double compute_mean(const double *readings, size_t count) {
    if (readings == NULL || count == 0) {
        return 0.0;
    }

    double sum = 0.0;
    for (size_t i = 0; i < count; ++i) {
        sum += readings[i];
    }
    return sum / (double)count;
}

static void print_batch_summary(const struct sensor_batch *batch) {
    if (batch == NULL) {
        return;
    }

    double mean = compute_mean(batch->readings, batch->count);
    printf("Capteur : %s | Mesures : %zu | Moyenne : %.2f C\n",
           batch->label, batch->count, mean);
}

int main(void) {
    const double cpu_temps[] = {48.5, 51.0, 49.5, 53.0};
    const struct sensor_batch batch = {
        .label = "CPU_CORE_0",
        .readings = cpu_temps,
        .count = sizeof(cpu_temps) / sizeof(cpu_temps[0]),
    };

    print_batch_summary(&batch);
    return EXIT_SUCCESS;
}
