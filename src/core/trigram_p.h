/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef SONNET_TRIGRAM_P_H
#define SONNET_TRIGRAM_P_H

#include <QChar>
#include <QDataStream>
#include <QList>
#include <QStringView>

namespace Sonnet
{
class Trigram;
class TrigramWeight;
class TrigramModel;
}

QDataStream &operator>>(QDataStream &stream, Sonnet::Trigram &trigram);
QDataStream &operator<<(QDataStream &stream, const Sonnet::Trigram &trigram);
QDataStream &operator>>(QDataStream &stream, Sonnet::TrigramWeight &weight);
QDataStream &operator<<(QDataStream &stream, const Sonnet::TrigramWeight &weight);
QDataStream &operator>>(QDataStream &stream, Sonnet::TrigramModel &model);
QDataStream &operator<<(QDataStream &stream, const Sonnet::TrigramModel &model);

namespace Sonnet
{

/** A trigram for language detection. */
class Trigram
{
public:
    explicit Trigram() = default;
    explicit Trigram(QStringView s)
    {
        Q_ASSERT(s.size() == 3);
        trigram[0] = s[0].toCaseFolded();
        trigram[1] = s[1].toCaseFolded();
        trigram[2] = s[2].toCaseFolded();
    }

    constexpr explicit Trigram(QChar t1, QChar t2, QChar t3)
        : trigram{t1, t2, t3}
    {
    }

    [[nodiscard]] constexpr std::strong_ordering operator<=>(const Trigram &other) const
    {
        return std::tie(trigram[0], trigram[1], trigram[2]) <=> std::tie(other.trigram[0], other.trigram[1], other.trigram[2]);
    }
    [[nodiscard]] constexpr bool operator==(const Trigram &other) const
    {
        return std::tie(trigram[0], trigram[1], trigram[2]) == std::tie(other.trigram[0], other.trigram[1], other.trigram[2]);
    }

    constexpr operator QStringView() const
    {
        return QStringView(trigram);
    }

private:
    QChar trigram[3];

    friend QDataStream & ::operator>>(QDataStream &stream, Sonnet::Trigram &trigram);
    friend QDataStream & ::operator<<(QDataStream &stream, const Sonnet::Trigram &trigram);
};

/** Weight of a trigram in a language model. */
class TrigramWeight
{
public:
    Trigram trigram;
    int16_t weight = -1;
};

/** A set of ordered trigram weights describing a language. */
class TrigramModel
{
public:
    static constexpr inline auto Size = 300;

    [[nodiscard]] int16_t weight(Trigram t) const
    {
        auto it = std::ranges::lower_bound(m_model, t, {}, [](auto &&w) {
            return w.trigram;
        });
        return (it == std::end(m_model) || (*it).trigram != t) ? (int16_t)-1 : (*it).weight;
    }

    [[nodiscard]] qsizetype size() const
    {
        return m_model.size();
    }

    QList<TrigramWeight> m_model;
};
}

#endif
