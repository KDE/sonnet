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

    struct ScriptEntry {
        QChar::Script script;
        QString lang;
        uint16_t lang_idx;
    };
    std::vector<ScriptEntry> scriptMap;

    out << "#include \"trigram_p.h\"\n";
    out << "#include <QLatin1StringView>\n";
    out << "struct {\n";
    out << "   uint16_t lang_idx;\n";
    out << "   Sonnet::TrigramModel model;\n";
    out << "} static constexpr const trigram_models[] = {\n";
    for (auto langIt = files.begin(); langIt != files.end(); ++langIt) {
        const auto fname = *langIt;
        QFile fin(td.filePath(fname));
        if (!fin.open(QFile::ReadOnly | QFile::Text)) {
            qFatal() << fin.errorString() << fin.fileName();
        }
        QTextStream stream(&fin);

        QHash<QChar::Script, int> scriptCounts;

        std::vector<Sonnet::TrigramWeight> model;
        while (!stream.atEnd()) {
            const QString line = stream.readLine();
            if (const QRegularExpressionMatch match = rx.match(line); match.hasMatch()) {
                model.push_back({.trigram = Sonnet::Trigram(line.left(3)), .weight = match.capturedView(1).toShort()});
                for (auto i = 0; i < 3; ++i) {
                    const auto c = line[i];
                    if (!c.isLetter() || c.script() == QChar::Script_Common || c.script() == QChar::Script_Inherited) {
                        continue;
                    }
                    scriptCounts[c.script()]++;
                }
            }
        }
        std::ranges::sort(model, {}, [](auto &&w) {
            return w.trigram;
        });

        out << "  {" << std::distance(files.begin(), langIt) << ", Sonnet::TrigramModel{ // " << fname << "\n";
        for (const auto w : model) {
            const QStringView t = w.trigram;
            out << "    Sonnet::TrigramWeight{Sonnet::Trigram{QChar(" << (uint16_t)t[0].unicode() << "), QChar(" << (uint16_t)t[1].unicode() << "), QChar("
                << (uint16_t)t[2].unicode() << ")}, " << w.weight << "}, // '" << QStringView(w.trigram) << "'\n";
        }
        out << "  }},\n";

        for (const auto [scipt, count] : scriptCounts.asKeyValueRange()) {
            if (count < 100) {
                continue;
            }
            scriptMap.push_back({.script = scipt, .lang = fname, .lang_idx = (uint16_t)std::distance(files.begin(), langIt)});
        }
    }
    out << "};\n";

    out << "static constexpr const char lang_string_tab[] =\n";
    for (const auto &lang : files) {
        out << "  \"" << lang << "\"\n";
    }
    out << ";\n";

    out << "struct {\n";
    out << "  uint16_t offset;\n";
    out << "  uint16_t size;\n";
    out << "} static constexpr const lang_tab[] = {\n";
    for (uint16_t offset = 0; const auto &lang : files) {
        out << "  {" << offset << ", " << lang.size() << "}, // " << lang << "\n";
        offset += lang.size();
    }
    out << "};\n";

    std::ranges::sort(scriptMap, [](const auto &lhs, const auto &rhs) {
        return std::tie(lhs.script, lhs.lang) < std::tie(rhs.script, rhs.lang);
    });
    out << "struct {\n";
    out << "  QChar::Script script;\n";
    out << "  uint16_t lang_idx;\n";
    out << "} static constexpr const script_map[] = {\n";
    for (const auto &entry : scriptMap) {
        out << "  {QChar::Script(" << entry.script << "), " << entry.lang_idx << "}, // " << entry.lang << "\n";
    }
    out << "};\n";
}
