// A setting the SID player session changes for as long as it runs.
#ifndef CUSTOM_SID_OVERRIDE_H_
#define CUSTOM_SID_OVERRIDE_H_

typedef struct {
    int user;    // the user's value
    int applied; // what the session set
} sid_override_t;

// Remembers the user's value and returns it. 'current' is the stored value; it is
// the user's own unless a running session put it there.
static inline int sid_override_user(sid_override_t &o, bool active, int current)
{
    if (!active || current != o.applied) {
        o.user = current;
    }
    return o.user;
}

// The value to store when the session ends: a setting the user changed while the
// session ran stays as it is.
static inline int sid_override_end(const sid_override_t &o, int current)
{
    return (current == o.applied) ? o.user : current;
}

#endif /* CUSTOM_SID_OVERRIDE_H_ */
