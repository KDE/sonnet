/**
 * parsetrigrams.cpp
 *
 * Parse a set of trigram files into a QMap, and serialize to stdout.
 * Note: we allow this data to be read into QHash. We use QMap here
 * to get deterministic output from run to run.
 *
 * SPDX-FileCopyrightText: 2006 Jacob Rideout <kde@jacobrideout.net>
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "../src/core/trigram_p.h"

#include <QDir>
#include <QFile>
#include <QMap>
#include <QRegularExpression>
#include <QString>
#include <QTextStream>

int main(int argc, char **argv)
{
    if (argc < 2) {
        return 1;
    }

    QFile sout;
    if (!sout.open(stdout, QIODevice::WriteOnly | QIODevice::Truncate)) {
        qFatal() << sout.errorString() << sout.fileName();
    }
    QTextStream out(&sout);

    QString path = QLatin1String(argv[1]);
    QDir td(path);

    const QRegularExpression rx(QStringLiteral("(?:.{3})\\s+(.*)"));
    QStringList files = td.entryList(QDir::Files);
    std::ranges::sort(files);
    uint32_t lang_offset = 0;

    out << "#include \"trigram_p.h\"\n";
    out << "#include <QLatin1StringView>\n";
    out << "struct {\n";
    out << "   uint32_t lang_offset;\n";
    out << "   uint32_t lang_len;\n";
    out << "   Sonnet::TrigramModel model;\n";
    out << "} static constexpr const trigram_models[] = {\n";
    for (const QString &fname : files) {
        QFile fin(td.filePath(fname));
        if (!fin.open(QFile::ReadOnly | QFile::Text)) {
            qFatal() << fin.errorString() << fin.fileName();
        }
        QTextStream stream(&fin);

        std::vector<Sonnet::TrigramWeight> model;
        while (!stream.atEnd()) {
            const QString line = stream.readLine();
            if (const QRegularExpressionMatch match = rx.match(line); match.hasMatch()) {
                model.push_back({.trigram = Sonnet::Trigram(line.left(3)), .weight = match.capturedView(1).toShort()});
            }
        }
        std::ranges::sort(model, {}, [](auto &&w) {
            return w.trigram;
        });

        out << "  {" << lang_offset << ", " << fname.size() << ", Sonnet::TrigramModel{ // " << fname << "\n";
        for (const auto w : model) {
            const QStringView t = w.trigram;
            out << "    Sonnet::TrigramWeight{Sonnet::Trigram{QChar(" << (uint16_t)t[0].unicode() << "), QChar(" << (uint16_t)t[1].unicode() << "), QChar("
                << (uint16_t)t[2].unicode() << ")}, " << w.weight << "}, // '" << QStringView(w.trigram) << "'\n";
        }
        out << "  }},\n";
        lang_offset += fname.size();
    }
    out << "};\n";

    out << "static constexpr const char lang_string_tab[] =\n";
    for (const auto &lang : files) {
        out << "  \"" << lang << "\"\n";
    }
    out << ";\n";
}
