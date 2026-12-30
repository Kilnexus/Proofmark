#ifndef PROOFMARK_DIAGNOSTIC_H
#define PROOFMARK_DIAGNOSTIC_H

#include <columnzero/source.h>

#ifdef __cplusplus
extern "C" {
#endif

enum pm_severity {
    PM_NOTE = 1,
    PM_WARNING = 2,
    PM_ERROR = 3
};

/* Each text field is borrowed and length-delimited. The caller decides
   policy, rendering, storage and how long to retain the backing buffers. */
struct pm_diagnostic {
    struct cz_span location;
    enum pm_severity severity;
    struct cz_text code;
    struct cz_text message;
};

/* Structural validation only. Code and message must both be nonempty.
   A valid record is not a verdict, a pass or a build authorization. */
bool pm_diagnostic_valid(const struct pm_diagnostic *diagnostic);

#ifdef __cplusplus
}
#endif

#endif
