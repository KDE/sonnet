/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "trigram_p.h"

#include <QDataStream>

using namespace Sonnet;

static_assert(sizeof(TrigramWeight) == 8);

QDataStream &operator>>(QDataStream &stream, Trigram &trigram)
{
    stream >> trigram.trigram[0] >> trigram.trigram[1] >> trigram.trigram[2];
    return stream;
}

QDataStream &operator<<(QDataStream &stream, const Sonnet::Trigram &trigram)
{
    stream << trigram.trigram[0] << trigram.trigram[1] << trigram.trigram[2];
    return stream;
}

QDataStream &operator>>(QDataStream &stream, TrigramWeight &weight)
{
    stream >> weight.trigram >> weight.weight;
    return stream;
}

QDataStream &operator<<(QDataStream &stream, const Sonnet::TrigramWeight &weight)
{
    stream << weight.trigram << weight.weight;
    return stream;
}

QDataStream &operator>>(QDataStream &stream, TrigramModel &model)
{
    stream >> model.m_model;
    return stream;
}

QDataStream &operator<<(QDataStream &stream, const Sonnet::TrigramModel &model)
{
    stream << model.m_model;
    return stream;
}
