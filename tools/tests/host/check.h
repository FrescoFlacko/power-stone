/* The test macros of tools/tests/host: count failures, print where, never stop at the first. */
#ifndef HOST_CHECK_H
#define HOST_CHECK_H
#include <math.h>
#include <stdio.h>

static int check_count, check_failures;

#define CHECK(condition) \
    ((void)(check_count++, (condition) ? 0 : (check_failures++, \
        fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #condition))))
#define CHECK_NEAR(got, want, tolerance) \
    do { \
        double got_ = (got), want_ = (want); \
        check_count++; \
        if (!(fabs(got_ - want_) <= (tolerance))) { \
            check_failures++; \
            fprintf(stderr, "%s:%d: %s = %.9g, expected %.9g\n", __FILE__, __LINE__, #got, got_, want_); \
        } \
    } while (0)

static int check_report(const char *name)
{
    printf("%s: %d checks, %d failed\n", name, check_count, check_failures);
    return check_failures != 0;
}
#endif
