#include <proofmark/diagnostic.h>

#include <stdio.h>

static int checks = 0;
static int failures = 0;

#define CHECK(test) do {                                                       \
    ++checks;                                                                  \
    if (!(test)) {                                                             \
        ++failures;                                                            \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #test);       \
    }                                                                          \
} while (0)

int main(void)
{
    const char id[] = {'E', '1'};
    const struct cz_text file = {"input.c", 7};

    struct pm_diagnostic d = {
        {file, {2, 0}, {2, 0}}, PM_NOTE, {id, sizeof id}, {"error", 5}
    };
    CHECK(!pm_diagnostic_valid(NULL));
    CHECK(pm_diagnostic_valid(&d));
    CHECK(d.location.file.data == file.data && d.location.file.size == file.size);

    /* Every severity is structurally valid; none of them is a verdict. */
    d.severity = PM_WARNING;
    CHECK(pm_diagnostic_valid(&d));
    d.severity = PM_ERROR;
    CHECK(pm_diagnostic_valid(&d));
    d.severity = (enum pm_severity)0;
    CHECK(!pm_diagnostic_valid(&d));
    d.severity = (enum pm_severity)4;
    CHECK(!pm_diagnostic_valid(&d));
    d.severity = PM_ERROR;

    /* Invalid locations: end before start, mixed unknown columns, empty. */
    d.location.end.column = 1;
    CHECK(!pm_diagnostic_valid(&d));
    d.location.end.column = 0;
    d.location.end.line = 3;
    CHECK(!pm_diagnostic_valid(&d));
    d.location.end.line = 2;
    d.location.start.column = 1;
    CHECK(!pm_diagnostic_valid(&d));
    d.location.start.column = 0;
    d.location.end.column = 0;
    d.location.start.line = 0;
    d.location.start.column = 1;
    CHECK(!pm_diagnostic_valid(&d));
    d.location = (struct cz_span){{NULL, 0}, {0, 0}, {0, 0}};
    CHECK(!pm_diagnostic_valid(&d));
    d.location = (struct cz_span){file, {5, 1}, {4, 9}};
    CHECK(!pm_diagnostic_valid(&d));
    d.location = (struct cz_span){file, {0, 0}, {0, 0}};
    CHECK(pm_diagnostic_valid(&d));       /* structurally valid, wholly unknown */
    d.location = (struct cz_span){file, {2, 0}, {2, 0}};
    CHECK(pm_diagnostic_valid(&d));       /* structurally valid, line only */
    d.location = (struct cz_span){file, {2, 1}, {4, 9}};
    CHECK(pm_diagnostic_valid(&d));

    /* Code and message are both required to be nonempty. */
    d.code.data = NULL;
    CHECK(!pm_diagnostic_valid(&d));
    d.code.data = id;
    d.code.size = 0;
    CHECK(!pm_diagnostic_valid(&d));
    d.code.size = sizeof id;
    d.message.data = NULL;
    CHECK(!pm_diagnostic_valid(&d));
    d.message.data = "error";
    d.message.size = 0;
    CHECK(!pm_diagnostic_valid(&d));
    d.message.size = 5;
    CHECK(pm_diagnostic_valid(&d));

    /* The same location rules are the ones exposed by ColumnZero. */
    CHECK(cz_span_valid((struct cz_span){file, {2, 1}, {4, 9}}));
    CHECK(!cz_span_valid((struct cz_span){file, {5, 1}, {4, 9}}));

    printf("proofmark.test: checks=%d failures=%d\n", checks, failures);
    return failures ? 1 : 0;
}
