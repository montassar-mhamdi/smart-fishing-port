#ifndef STATISTICSDIALOG_H
#define STATISTICSDIALOG_H

#include <QDialog>
#include <QWidget>
#include <QList>
#include <QColor>
#include <QString>
#include <QTimer>

class DonutChartWidget;
class AnimatedBarWidget;

// ──────────────────────────────────────────────────────────────────────────────
//  Main Statistics Dialog
// ──────────────────────────────────────────────────────────────────────────────
class StatisticsDialog : public QDialog
{
    Q_OBJECT
public:
    explicit StatisticsDialog(QWidget *parent = nullptr);

private:
    int m_total         = 0;
    int m_actifs        = 0;
    int m_inactifs      = 0;
    int m_valides       = 0;
    int m_expireBientot = 0;
    int m_expires       = 0;

    void loadStats();
};

// ──────────────────────────────────────────────────────────────────────────────
//  Interactive donut chart — hover shows tooltip + pulls out the segment
// ──────────────────────────────────────────────────────────────────────────────
class DonutChartWidget : public QWidget
{
    Q_OBJECT
public:
    struct Slice {
        QString label;
        int     value;
        QColor  color;
    };

    explicit DonutChartWidget(QWidget *parent = nullptr);
    void setData(const QList<Slice> &slices, int total,
                 const QString &centerText = "");

protected:
    void paintEvent(QPaintEvent *) override;
    void mouseMoveEvent(QMouseEvent *ev) override;
    void leaveEvent(QEvent *) override;

private:
    QList<Slice> m_slices;
    int          m_total   = 0;
    int          m_hovered = -1;
    QString      m_centerText;
};

// ──────────────────────────────────────────────────────────────────────────────
//  Animated horizontal bar chart — bars sweep in on show
// ──────────────────────────────────────────────────────────────────────────────
class AnimatedBarWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal anim READ anim WRITE setAnim)
public:
    struct Bar {
        QString label;
        int     value;
        QColor  color;
    };

    explicit AnimatedBarWidget(QWidget *parent = nullptr);
    void setData(const QList<Bar> &bars, int total);

    qreal anim() const     { return m_anim; }
    void  setAnim(qreal v) { m_anim = qBound(0.0, v, 1.0); update(); }

protected:
    void paintEvent(QPaintEvent *) override;
    void showEvent(QShowEvent *) override;

private slots:
    void tick();

private:
    QList<Bar> m_bars;
    int        m_total = 0;
    qreal      m_anim  = 0.0;
    QTimer    *m_timer = nullptr;
};

#endif // STATISTICSDIALOG_H
