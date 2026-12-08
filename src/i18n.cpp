// SPDX-License-Identifier: GPL-2.0-or-later
#include "i18n.hpp"
#include "i18n_lookup.hpp"

#include <obs-module.h>
#include <plugin-support.h>

#include <QByteArray>
#include <QFile>
#include <QHash>
#include <QIODevice>

#include <mutex>
#include <set>
#include <string>

static QByteArray decode_locale_value(const QByteArray &value)
{
	QByteArray decoded;
	decoded.reserve(value.size());
	for (qsizetype i = 0; i < value.size(); ++i) {
		const char c = value.at(i);
		if (c == '\\' && i + 1 < value.size()) {
			const char escaped = value.at(++i);
			decoded.append(escaped == 'n' ? '\n' : escaped);
		} else {
			decoded.append(c);
		}
	}
	return decoded;
}

static const QHash<QByteArray, QByteArray> &embedded_spanish_locale()
{
	static const QHash<QByteArray, QByteArray> locale = [] {
		QHash<QByteArray, QByteArray> values;
		QFile file(":/obs-multiview-pro/locale/es-ES.ini");
		if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
			obs_log(LOG_ERROR, "embedded Spanish locale is unavailable");
			return values;
		}

		while (!file.atEnd()) {
			QByteArray line = file.readLine();
			if (line.endsWith('\n'))
				line.chop(1);
			if (line.endsWith('\r'))
				line.chop(1);
			if (line.isEmpty() || line.startsWith('#'))
				continue;

			const qsizetype equals = line.indexOf('=');
			if (equals <= 0 || equals + 2 >= line.size() || line.at(equals + 1) != '"' || !line.endsWith('"'))
				continue;
			values.insert(line.left(equals), decode_locale_value(line.mid(equals + 2, line.size() - equals - 3)));
		}
		return values;
	}();
	return locale;
}

QString T(const char *key)
{
	const char *text = obs_module_text(key);
	const bool missing = text == key;
	if (missing) {
		/* Not in any locale file: logged once per key. */
		static std::mutex mutex;
		static std::set<std::string> reported;
		std::lock_guard<std::mutex> lock(mutex);
		if (reported.insert(key).second)
			obs_log(LOG_WARNING, "missing text for locale key '%s'", key);
	}

	const QByteArray fallback = missing ? embedded_spanish_locale().value(QByteArray(key)) : QByteArray();
	const std::string_view spanish = fallback.isEmpty()
						 ? std::string_view()
						 : std::string_view(fallback.constData(), static_cast<size_t>(fallback.size()));
	const std::string_view resolved = resolve_locale_text(key, text, spanish);
	return QString::fromUtf8(resolved.data(), static_cast<qsizetype>(resolved.size()));
}

QString T(const char *key, const QString &arg1)
{
	return T(key).arg(arg1);
}

QString T(const char *key, const QString &arg1, const QString &arg2)
{
	return T(key).arg(arg1, arg2);
}
