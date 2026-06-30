TEMPLATE = subdirs

# Ensure they build in the order listed
CONFIG += ordered

SUBDIRS += \
    Controller \
    Galaxy \
    View \
    Launcher

# Only add test projects if we are in Debug mode
CONFIG(debug, debug|release) {
    SUBDIRS += Testing
}
