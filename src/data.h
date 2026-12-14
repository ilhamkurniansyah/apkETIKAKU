#pragma once

#include <QColor>
#include <QString>
#include <QStringList>
#include <QVector>

// Static content that the comp shows across its fifteen frames. Everything is
// plain data so a screen can be read from the model instead of hard-coded into
// its widget tree.

struct Category {
    QString key;
    QString name;
    QString note;
    QColor tint;
    QColor text;
};

struct LessonSection {
    enum Kind { Paragraph, Callout, Positive, Negative, Numbered };
    Kind kind = Paragraph;
    QString heading;
    QString body;
    QStringList bullets;
    QString caption;
};

struct Lesson {
    QString slug;
    QString category;
    QString eyebrow;
    QString title;
    QString summary;
    int minutes = 5;
    int progress = 0;
    int totalSections = 5;
    QVector<LessonSection> sections;
    QString takeawayTitle;
    QString takeawayBody;
};

struct QuizOption {
    QString letter;
    QString text;
};

struct QuizQuestion {
    QString prompt;
    QVector<QuizOption> options;
    int answer = 0;
    QString explanation;
};

struct Quiz {
    QString title;
    QString category;
    int minutes = 3;
    int points = 30;
    QVector<QuizQuestion> questions;
};

struct SimulationChoice {
    QString letter;
    QString label;
    QString consequence;
    QString feedback;
    bool best = false;
};

struct Simulation {
    QString slug;
    QString category;
    QString valueName;
    QString valueLine;
    QString title;
    QString situation;
    QString prompt;
    QString illustration;
    int minutes = 3;
    QVector<SimulationChoice> choices;
    QString reflectionLead;
    QString reflectionBody;
    QStringList outcomes;
    QStringList questionChecks;
};

struct Challenge {
    QString title;
    QString description;
    int reward = 30;
    int done = 0;
    int of = 1;
    bool finished = false;
};

struct Achievement {
    QString title;
    QString description;
    QString note;
    bool unlocked = false;
    bool secret = false;
};

struct LeaderRow {
    int rank = 0;
    QString name;
    int points = 0;
    QString level;
    bool me = false;
};

namespace Data {

const QVector<Category> &categories();
const QVector<Lesson> &lessons();
const Lesson &lesson(const QString &slug);
const QVector<Quiz> &quizzes();
const QVector<Simulation> &simulations();
const Simulation &simulation(const QString &slug);
const QVector<Challenge> &challenges();
const QVector<Achievement> &achievements();
const QVector<LeaderRow> &leaders();

// Profile values shown in the app bar and dashboards.
inline constexpr const char *kUserName = "Abel";
inline constexpr int kPoints = 1250;
inline constexpr int kLevel = 4;
inline constexpr const char *kLevelName = "Pembelajar";
inline constexpr int kStreak = 7;
inline constexpr int kWeekPoints = 120;

}  // namespace Data