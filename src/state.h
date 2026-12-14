#pragma once

#include <QHash>
#include <QObject>
#include <QSet>
#include <QSettings>
#include <QString>

// Single source of truth for anything the learner changes: sign-in, lesson
// progress, quiz/simulation results, challenge completions and points.
// Persisted with QSettings so it survives a restart.
class State : public QObject
{
    Q_OBJECT
public:
    static State &instance();

    // Auth (demo: format is checked, no server involved).
    bool signedIn() const { return m_signedIn; }
    QString name() const { return m_name; }
    QString email() const { return m_email; }
    bool signIn(const QString &identity, const QString &password, bool registration,
                const QString &name, const QString &confirm, QString *error);
    void signOut();

    // Progress.
    int points() const { return m_points; }
    void setPoints(int points) { m_points = points; }
    int streak() const { return m_streak; }
    void setStreak(int streak) { m_streak = streak; }
    int level() const { return 1 + m_points / 400; }
    QString levelName() const;
    int lessonPercent(const QString &slug) const;
    void markLesson(const QString &slug, int percent);
    int lessonsCompleted() const;
    void setLessonsCompleted(int count);
    int simulationsCompleted() const { return m_simulations.size(); }
    void setSimulationsCompleted(int count);
    int quizzesCompleted() const { return m_quizCount; }
    void setQuizzesCompleted(int count);
    int quizCorrect() const { return m_quizCorrect; }
    int quizTotal() const { return m_quizTotal; }
    void recordQuiz(int correct, int total);
    bool simulationDone(const QString &slug) const { return m_simulations.contains(slug); }
    void recordSimulation(const QString &slug, bool best);
    bool challengeDone(int index) const { return m_challenges.contains(index); }
    void completeChallenge(int index, int reward);
    int challengesCompleted() const { return m_challenges.size(); }
    void setChallengesCompleted(int count);
    int leaderRank() const;
    QString lastActive() const { return m_lastActive; }

    void reset();

signals:
    void changed();

private:
    State();
    void load();
    void touchDay();

public:
    void save();

    QSettings m_settings;
    bool m_signedIn = false;
    QString m_name;
    QString m_email;
    int m_points = 1250;
    int m_streak = 7;
    QString m_lastActive;
    QHash<QString, int> m_lessons;
    QSet<QString> m_simulations;
    QSet<int> m_challenges;
    int m_quizCount = 0;
    int m_quizCorrect = 0;
    int m_quizTotal = 0;
};
