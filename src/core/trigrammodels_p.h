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
};

}

#endif
