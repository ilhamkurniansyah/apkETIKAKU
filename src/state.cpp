#include "state.h"

#include <QDate>
#include <QSet>

#include "data.h"

namespace {

const char *kPrefix = "state/";

}  // namespace

State &State::instance()
{
    static State self;
    return self;
}

State::State() : m_settings(QStringLiteral("EtikaKu"), QStringLiteral("EtikaKu"))
{
    load();
}

void State::load()
{
    m_signedIn = m_settings.value(QLatin1String(kPrefix) + "signedIn", false).toBool();
    m_name = m_settings.value(QLatin1String(kPrefix) + "name", QString()).toString();
    m_email = m_settings.value(QLatin1String(kPrefix) + "email", QString()).toString();
    m_points = m_settings.value(QLatin1String(kPrefix) + "points", 1250).toInt();
    m_streak = m_settings.value(QLatin1String(kPrefix) + "streak", 7).toInt();
    m_lastActive = m_settings.value(QLatin1String(kPrefix) + "lastActive", QString()).toString();

    m_lessons.clear();
    m_settings.beginGroup(QLatin1String(kPrefix) + "lessons");
    const QStringList keys = m_settings.allKeys();
    for (const QString &key : keys)
        m_lessons.insert(key, m_settings.value(key, 0).toInt());
    m_settings.endGroup();

    for (const QString &slug :
         m_settings.value(QLatin1String(kPrefix) + "simulations").toStringList())
        m_simulations.insert(slug);
    const QVariantList savedChallenges =
        m_settings.value(QLatin1String(kPrefix) + "challenges").toList();
    for (const QVariant &value : savedChallenges)
        m_challenges.insert(value.toInt());
    m_quizCount = m_settings.value(QLatin1String(kPrefix) + "quizCount", 0).toInt();
    m_quizCorrect = m_settings.value(QLatin1String(kPrefix) + "quizCorrect", 0).toInt();
    m_quizTotal = m_settings.value(QLatin1String(kPrefix) + "quizTotal", 0).toInt();
}

void State::save()
{
    m_settings.setValue(QLatin1String(kPrefix) + "signedIn", m_signedIn);
    m_settings.setValue(QLatin1String(kPrefix) + "name", m_name);
    m_settings.setValue(QLatin1String(kPrefix) + "email", m_email);
    m_settings.setValue(QLatin1String(kPrefix) + "points", m_points);
    m_settings.setValue(QLatin1String(kPrefix) + "streak", m_streak);
    m_settings.setValue(QLatin1String(kPrefix) + "lastActive", m_lastActive);

    m_settings.beginGroup(QLatin1String(kPrefix) + "lessons");
    for (auto it = m_lessons.constBegin(); it != m_lessons.constEnd(); ++it)
        m_settings.setValue(it.key(), it.value());
    m_settings.endGroup();

    m_settings.setValue(QLatin1String(kPrefix) + "simulations",
                        QVariant(QStringList(m_simulations.values())));
    QVariantList savedChallenges;
    for (int index : m_challenges)
        savedChallenges.append(index);
    m_settings.setValue(QLatin1String(kPrefix) + "challenges", savedChallenges);
    m_settings.setValue(QLatin1String(kPrefix) + "quizCount", m_quizCount);
    m_settings.setValue(QLatin1String(kPrefix) + "quizCorrect", m_quizCorrect);
    m_settings.setValue(QLatin1String(kPrefix) + "quizTotal", m_quizTotal);
    m_settings.sync();
    emit changed();
}

void State::touchDay()
{
    const QString today = QDate::currentDate().toString(Qt::ISODate);
    if (m_lastActive == today)
        return;
    if (m_lastActive == QDate::currentDate().addDays(-1).toString(Qt::ISODate))
        ++m_streak;
    else
        m_streak = 1;
    m_lastActive = today;
}

bool State::signIn(const QString &identity, const QString &password, bool registration,
                   const QString &name, const QString &confirm, QString *error)
{
    const QString trimmedName = name.trimmed();
    const QString trimmedEmail = identity.trimmed();
    QString problem;
    if (registration && trimmedName.isEmpty())
        problem = QStringLiteral("Nama tidak boleh kosong.");
    else if (!trimmedEmail.contains(QLatin1Char('@'))
             || !trimmedEmail.contains(QLatin1Char('.'))
             || trimmedEmail.startsWith(QLatin1Char('@')))
        problem = QStringLiteral("Masukkan alamat email yang valid.");
    else if (password.size() < 8)
        problem = QStringLiteral("Kata sandi minimal 8 karakter.");
    else if (registration && password != confirm)
        problem = QStringLiteral("Kata sandi dan ulangannya tidak sama.");

    if (!problem.isEmpty()) {
        if (error)
            *error = problem;
        return false;
    }

    m_signedIn = true;
    m_email = trimmedEmail;
    m_name = registration ? trimmedName
                          : trimmedEmail.section(QLatin1Char('@'), 0, 0);
    if (m_name.isEmpty())
        m_name = QStringLiteral("Abel");
    save();
    return true;
}

void State::signOut()
{
    m_signedIn = false;
    save();
}

QString State::levelName() const
{
    const int level = this->level();
    if (level <= 2)
        return QStringLiteral("Pemula");
    if (level <= 4)
        return QStringLiteral("Pembelajar");
    if (level <= 6)
        return QStringLiteral("Penjelajah");
    return QStringLiteral("Penggerak");
}

int State::lessonPercent(const QString &slug) const
{
    int percent = m_lessons.value(slug, -1);
    if (percent >= 0)
        return percent;
    // Preset progress in the catalogue counts until the learner overrides it.
    for (const Lesson &lesson : Data::lessons())
        if (lesson.slug == slug)
            return lesson.progress;
    return 0;
}

void State::markLesson(const QString &slug, int percent)
{
    const int before = lessonPercent(slug);
    const int value = qMax(before, qBound(0, percent, 100));
    m_lessons.insert(slug, value);
    if (before < 100 && value >= 100) {
        m_points += 30;
        touchDay();
    }
    save();
}

int State::lessonsCompleted() const
{
    int count = 0;
    for (const Lesson &lesson : Data::lessons())
        if (lessonPercent(lesson.slug) >= 100)
            ++count;
    return count;
}

void State::recordQuiz(int correct, int total)
{
    ++m_quizCount;
    m_quizCorrect += correct;
    m_quizTotal += total;
    m_points += 30;
    touchDay();
    save();
}

void State::recordSimulation(const QString &slug, bool best)
{
    if (!m_simulations.contains(slug)) {
        m_simulations.insert(slug);
        m_points += best ? 40 : 20;
        touchDay();
    }
    save();
}

void State::completeChallenge(int index, int reward)
{
    if (m_challenges.contains(index))
        return;
    m_challenges.insert(index);
    m_points += reward;
    touchDay();
    save();
}

int State::leaderRank() const
{
    int rank = 1;
    for (const LeaderRow &row : Data::leaders())
        if (row.points > m_points)
            ++rank;
    return rank;
}

void State::reset()
{
    m_signedIn = false;
    m_name.clear();
    m_email.clear();
    m_points = 1250;
    m_streak = 7;
    m_lastActive.clear();
    m_lessons.clear();
    m_simulations.clear();
    m_challenges.clear();
    m_quizCount = 0;
    m_quizCorrect = 0;
    m_quizTotal = 0;
    save();
}
