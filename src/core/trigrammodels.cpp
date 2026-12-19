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

template<typename Str>
[[nodiscard]] static const TrigramModel *modelForLanguageImpl(Str lang)
{
#if HAVE_TRIGRAM_MODELS
    const auto it = std::ranges::lower_bound(
        trigram_models,
        lang,
        [](const auto &lhs, const auto &rhs) {
            return lhs < rhs;
        },
        [](const auto &m) {
            return QLatin1StringView(lang_string_tab + lang_tab[m.lang_idx].offset, lang_tab[m.lang_idx].size);
        });
    return it != std::end(trigram_models) && QLatin1StringView(lang_string_tab + lang_tab[(*it).lang_idx].offset, lang_tab[(*it).lang_idx].size) == lang
        ? &(*it).model
        : nullptr;
#else
    Q_UNUSED(lang);
    qCDebug(SONNET_LOG_CORE) << "Sonnet has not been built with trigram language detection models!";
    return nullptr;
#endif
}

const TrigramModel *TrigramModels::modelForLanguage(QStringView lang)
{
    return modelForLanguageImpl(lang);
}

const TrigramModel *TrigramModels::modelForLanguage(QLatin1StringView lang)
{
    return modelForLanguageImpl(lang);
}

std::ranges::subrange<const TrigramModels::Language *> TrigramModels::allLanguages()
{
    return std::ranges::subrange(std::begin(lang_tab), std::end(lang_tab));
}

std::ranges::subrange<const TrigramModels::ScriptLanguage *> TrigramModels::languagesForScript(QChar::Script script)
{
    return std::ranges::equal_range(script_map, script, {}, [](const TrigramModels::ScriptLanguage &e) {
        return e.script;
    });
}

TrigramModels::Language::operator QLatin1StringView() const
{
    return QLatin1StringView(lang_string_tab + offset, size);
}

TrigramModels::ScriptLanguage::operator QLatin1StringView() const
{
    return lang_tab[lang_idx];
}
