// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// User-visible text comes from data/locale/<lang>.ini (en-US.ini is the source
// of truth), loaded by OBS for its selected language; missing translations fall
// back to es-ES, which is also embedded for use when OBS has no locale files.
// Keys are dotted, grouped by where the text appears ("Menu.Layout",
// "Tile.OnAir", "Dialog.Tab.About").
// Placeholders are %1, %2 inside the value. UI thread or any thread after the
// module is loaded (the lookup is read-only).
//
// Adding a language only means adding data/locale/<lang>.ini.

#include <QString>

/* The text of `key` in the current language. If OBS has no translation, use
 * the embedded Spanish text and log one warning per key. */
QString T(const char *key);

/* T(key) with %1 (and %2) replaced. */
QString T(const char *key, const QString &arg1);
QString T(const char *key, const QString &arg1, const QString &arg2);
