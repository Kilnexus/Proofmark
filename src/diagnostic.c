#include <proofmark/diagnostic.h>

bool pm_diagnostic_valid(const struct pm_diagnostic *d)
{
    return d && cz_span_valid(d->location) &&
           (d->severity == PM_NOTE || d->severity == PM_WARNING ||
            d->severity == PM_ERROR) &&
           d->code.data && d->code.size && d->message.data && d->message.size;
}
