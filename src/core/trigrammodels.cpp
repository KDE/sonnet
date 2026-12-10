/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "trigrammodels_p.h"

#include "core_debug.h"

#if __has_include("trigrammodels_data.cpp")
#include "trigrammodels_data.cpp"
#define HAVE_TRIGRAM_MODELS 1
#else
#define HAVE_TRIGRAM_MODELS 0
#endif

using namespace Sonnet;

const TrigramModel *TrigramModels::modelForLanguage(QStringView lang)
{
#if HAVE_TRIGRAM_MODELS
    const auto it = std::ranges::lower_bound(
        trigram_models,
        lang,
        [](const auto &lhs, const auto &rhs) {
            return lhs < rhs;
        },
        [](const auto &m) {
            return QLatin1StringView(lang_string_tab + m.lang_offset, m.lang_len);
        });
    return it != std::end(trigram_models) && QLatin1StringView(lang_string_tab + (*it).lang_offset, (*it).lang_len) == lang ? &(*it).model : nullptr;
#else
    Q_UNUSED(lang);
    qCDebug(SONNET_LOG_CORE) << "Sonnet has not been built with trigram language detection models!";
    return nullptr;
#endif
}
