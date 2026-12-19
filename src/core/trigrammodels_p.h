/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef SONNET_TRIGRAMMODELS_P_H
#define SONNET_TRIGRAMMODELS_P_H

#include "trigram_p.h"

namespace Sonnet
{

/* Access to built-in language detection trigram models. */
class TrigramModels
{
public:
    /* Returns the model for the given language code if available, \c nullptr otherwise. */
    [[nodiscard]] static const TrigramModel *modelForLanguage(QStringView lang);
    [[nodiscard]] static const TrigramModel *modelForLanguage(QLatin1StringView lang);

    struct Language {
        [[nodiscard]] operator QLatin1StringView() const;

        uint16_t offset;
        uint16_t size;
    };

    [[nodiscard]] static std::ranges::subrange<const Language *> allLanguages();

    struct ScriptLanguage {
        [[nodiscard]] operator QLatin1StringView() const;

        QChar::Script script;
        uint16_t lang_idx;
    };

    [[nodiscard]] static std::ranges::subrange<const ScriptLanguage *> languagesForScript(QChar::Script script);
};

}

#endif
