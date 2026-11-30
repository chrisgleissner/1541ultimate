// Public members added to class Assembly.
    void clear_presets(void) {
        if (presets) {
            delete presets;
            presets = NULL;
        }
    }
