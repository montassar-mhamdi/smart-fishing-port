#include "statisticsdialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QPainter>
#include <QPainterPath>
#include <QSqlQuery>
#include <QFont>
#include <QDate>
#include <QtMath>
#include <QMouseEvent>
#include <QToolTip>
#include <QGraphicsDropShadowEffect>

// ══════════════════════════════════════════════════════════════════════════════
//  Palette
// ══════════════════════════════════════════════════════════════════════════════
static const QColor C_GREEN_LT ("#2ECC71");
static const QColor C_GREEN_DK ("#27AE60");
static const QColor C_BLUE_LT  ("#3498DB");
static const QColor C_BLUE_DK  ("#1E3A5F");
static const QColor C_ORANGE   ("#E67E22");
static const QColor C_RED      ("#E74C3C");
static const QColor C_GRAY     ("#95A5A6");
static const QColor C_BG       ("#F0F4F8");

// ══════════════════════════════════════════════════════════════════════════════
//  Helpers
// ══════════════════════════════════════════════════════════════════════════════
static void addShadow(QWidget *w, int blur = 18, int yOff = 4, int alpha = 40)
{
    auto *fx = new QGraphicsDropShadowEffect(w);
    fx->setBlurRadius(blur);
    fx->setOffset(0, yOff);
    fx->setColor(QColor(0, 0, 0, alpha));
    w->setGraphicsEffect(fx);
}

static QFrame* makeKpiCard(const QString &icon, const QString &value,
                           const QString &label,
                           const QString &bg1,  const QString &bg2)
{
    QFrame *card = new QFrame;
    card->setFixedHeight(120);
    card->setMinimumWidth(130);
    card->setStyleSheet(QString(
                            "QFrame {"
                            "  background: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
                            "              stop:0 %1, stop:1 %2);"
                            "  border-radius:16px;"
                            "}").arg(bg1, bg2));
    addShadow(card, 20, 6, 50);

    QVBoxLayout *lay = new QVBoxLayout(card);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(1);

    QLabel *li = new QLabel(icon);
    QFont fi; fi.setPointSize(20);
    li->setFont(fi);
    li->setAlignment(Qt::AlignCenter);
    lay->addWidget(li);

    QLabel *lv = new QLabel(value);
    QFont fv; fv.setPointSize(28); fv.setBold(true);
    lv->setFont(fv);
    lv->setAlignment(Qt::AlignCenter);
    lv->setStyleSheet("color:white;");
    lay->addWidget(lv);

    QLabel *lt = new QLabel(label);
    QFont ft; ft.setPointSize(9); ft.setBold(true); ft.setLetterSpacing(QFont::AbsoluteSpacing, 0.8);
    lt->setFont(ft);
    lt->setAlignment(Qt::AlignCenter);
    lt->setWordWrap(true);
    lt->setStyleSheet("color:rgba(255,255,255,200);");
    lay->addWidget(lt);

    return card;
}

static QFrame* makeDivider()
{
    QFrame *d = new QFrame;
    d->setFrameShape(QFrame::HLine);
    d->setStyleSheet("QFrame { background:#DDE3EA; max-height:1px; border:none; }");
    return d;
}

// ══════════════════════════════════════════════════════════════════════════════
//  StatisticsDialog — Constructor
// ══════════════════════════════════════════════════════════════════════════════
StatisticsDialog::StatisticsDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Tableau de Bord — Statistiques Pêcheurs");
    setMinimumSize(1100, 800);
    setStyleSheet("QDialog { background:" + C_BG.name() + "; }");

    loadStats();

    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(28, 22, 28, 22);
    root->setSpacing(20);

    // ── Title bar ──────────────────────────────────────────────────────────────
    {
        QLabel *title = new QLabel("📊  Tableau de Bord — Gestion des Pêcheurs");
        QFont tf; tf.setPointSize(17); tf.setBold(true);
        title->setFont(tf);
        title->setStyleSheet("color:#1E3A5F;");

        QLabel *sub = new QLabel(
            QString("Données au %1  —  %2 pêcheurs enregistrés")
                .arg(QDate::currentDate().toString("dddd dd MMMM yyyy"))
                .arg(m_total));
        sub->setStyleSheet("color:#5A7A9A; font-size:12px;");

        root->addWidget(title);
        root->addWidget(sub);
        root->addWidget(makeDivider());
    }

    // ── KPI row ───────────────────────────────────────────────────────────────
    {
        QHBoxLayout *row = new QHBoxLayout;
        row->setSpacing(14);

        row->addWidget(makeKpiCard("🎣", QString::number(m_total),
                                   "TOTAL PÊCHEURS",  "#1E3A5F", "#2E6A9E"));
        row->addWidget(makeKpiCard("✅", QString::number(m_actifs),
                                   "ACTIFS",           "#1DB954", "#27AE60"));
        row->addWidget(makeKpiCard("💤", QString::number(m_inactifs),
                                   "INACTIFS",         "#7F8C8D", "#5D6D7E"));
        row->addWidget(makeKpiCard("⚠️", QString::number(m_expireBientot),
                                   "EXPIRENT BIENTÔT", "#E67E22", "#D35400"));
        row->addWidget(makeKpiCard("⛔", QString::number(m_expires),
                                   "LICENCES EXPIRÉES","#E74C3C", "#C0392B"));

        root->addLayout(row);
    }

    root->addWidget(makeDivider());

    // ── Charts row ────────────────────────────────────────────────────────────
    {
        QHBoxLayout *chartsRow = new QHBoxLayout;
        chartsRow->setSpacing(18);

        // ── Left card: donut ──
        {
            QFrame *card = new QFrame;
            card->setStyleSheet(
                "QFrame { background:white; border-radius:16px; }");
            addShadow(card, 22, 5, 35);
            QVBoxLayout *lay = new QVBoxLayout(card);
            lay->setContentsMargins(16, 14, 16, 14);

            QLabel *tl = new QLabel("Répartition Actif / Inactif");
            QFont ct; ct.setPointSize(12); ct.setBold(true);
            tl->setFont(ct);
            tl->setStyleSheet("color:#1E3A5F;");
            tl->setAlignment(Qt::AlignCenter);
            lay->addWidget(tl);

            QLabel *hint = new QLabel("Survolez les segments pour plus de détails");
            hint->setStyleSheet("color:#95A5A6; font-size:10px; font-style:italic;");
            hint->setAlignment(Qt::AlignCenter);
            lay->addWidget(hint);

            auto *donut = new DonutChartWidget;
            donut->setMinimumSize(380, 360);
            donut->setData({
                            { "Actifs",   m_actifs,   C_GREEN_DK },
                            { "Inactifs", m_inactifs, C_RED      },
                            }, m_total, QString::number(m_total));
            lay->addWidget(donut);

            chartsRow->addWidget(card, 1);
        }

        // ── Right card: bars ──
        {
            QFrame *card = new QFrame;
            card->setStyleSheet(
                "QFrame { background:white; border-radius:16px; }");
            addShadow(card, 22, 5, 35);
            QVBoxLayout *lay = new QVBoxLayout(card);
            lay->setContentsMargins(16, 14, 16, 14);

            QLabel *tl = new QLabel("État des Licences de Pêche");
            QFont ct; ct.setPointSize(12); ct.setBold(true);
            tl->setFont(ct);
            tl->setStyleSheet("color:#1E3A5F;");
            tl->setAlignment(Qt::AlignCenter);
            lay->addWidget(tl);

            QLabel *hint = new QLabel("Les barres s'animent au chargement");
            hint->setStyleSheet("color:#95A5A6; font-size:10px; font-style:italic;");
            hint->setAlignment(Qt::AlignCenter);
            lay->addWidget(hint);

            auto *bars = new AnimatedBarWidget;
            bars->setMinimumSize(500, 360);
            bars->setData({
                           { "Licences valides",   m_valides,       C_GREEN_DK },
                           { "Expirent bientôt",   m_expireBientot, C_ORANGE   },
                           { "Licences expirées",  m_expires,       C_RED      },
                           }, m_total);
            lay->addWidget(bars);

            chartsRow->addWidget(card, 1);
        }

        root->addLayout(chartsRow);
    }

    // ── Bottom summary strip ──────────────────────────────────────────────────
    {
        QFrame *strip = new QFrame;
        strip->setStyleSheet(
            "QFrame { background: qlineargradient(x1:0,y1:0,x2:1,y2:0,"
            "         stop:0 #1E3A5F, stop:1 #2E6A9E);"
            "         border-radius:12px; padding:6px; }");
        addShadow(strip, 12, 4, 40);

        QHBoxLayout *sl = new QHBoxLayout(strip);
        sl->setContentsMargins(20, 10, 20, 10);

        int pctActif = (m_total > 0) ? qRound(100.0 * m_actifs   / m_total) : 0;
        int pctExp   = (m_total > 0) ? qRound(100.0 * m_expires  / m_total) : 0;
        int pctBient = (m_total > 0) ? qRound(100.0 * m_expireBientot / m_total) : 0;

        QString summary = QString(
                              "🟢 <b>%1%</b> des pêcheurs sont actifs&nbsp;&nbsp;·&nbsp;&nbsp;"
                              "🔴 <b>%2%</b> ont une licence expirée&nbsp;&nbsp;·&nbsp;&nbsp;"
                              "🟠 <b>%3%</b> expirent dans les 30 prochains jours"
                              ).arg(pctActif).arg(pctExp).arg(pctBient);

        QLabel *sumLabel = new QLabel(summary);
        sumLabel->setStyleSheet("color:white; font-size:12px;");
        sumLabel->setAlignment(Qt::AlignCenter);
        sumLabel->setTextFormat(Qt::RichText);
        sl->addWidget(sumLabel);

        root->addWidget(strip);
    }

    // ── Close button ──────────────────────────────────────────────────────────
    {
        QPushButton *btn = new QPushButton("  Fermer");
        btn->setFixedSize(150, 42);
        btn->setStyleSheet(
            "QPushButton { background:#1E3A5F; color:white; border-radius:10px;"
            "              font-size:14px; font-weight:bold; }"
            "QPushButton:hover   { background:#2E5A8F; }"
            "QPushButton:pressed { background:#152D4A; }");
        connect(btn, &QPushButton::clicked, this, &QDialog::accept);

        QHBoxLayout *br = new QHBoxLayout;
        br->addStretch();
        br->addWidget(btn);
        root->addLayout(br);
    }
}

// ──────────────────────────────────────────────────────────────────────────────
void StatisticsDialog::loadStats()
{
    QSqlQuery q;

    q.exec("SELECT COUNT(*) FROM pecheurs");
    if (q.next()) m_total = q.value(0).toInt();

    q.exec("SELECT COUNT(*) FROM pecheurs WHERE UPPER(statut) LIKE '%ACTIF%'");
    if (q.next()) m_actifs = q.value(0).toInt();

    m_inactifs = m_total - m_actifs;

    q.exec("SELECT COUNT(*) FROM pecheurs WHERE date_expiration > SYSDATE + 30");
    if (q.next()) m_valides = q.value(0).toInt();

    q.exec("SELECT COUNT(*) FROM pecheurs "
           "WHERE date_expiration BETWEEN SYSDATE AND SYSDATE + 30");
    if (q.next()) m_expireBientot = q.value(0).toInt();

    q.exec("SELECT COUNT(*) FROM pecheurs WHERE date_expiration < SYSDATE");
    if (q.next()) m_expires = q.value(0).toInt();
}

// ══════════════════════════════════════════════════════════════════════════════
//  DonutChartWidget
// ══════════════════════════════════════════════════════════════════════════════
DonutChartWidget::DonutChartWidget(QWidget *parent)
    : QWidget(parent)
{
    setMouseTracking(true);
}

void DonutChartWidget::setData(const QList<Slice> &slices, int total,
                               const QString &centerText)
{
    m_slices     = slices;
    m_total      = total;
    m_centerText = centerText;
    m_hovered    = -1;
    update();
}

void DonutChartWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const int cx = width()  / 2;
    const int cy = height() / 2 - 20;
    const int outerR = qMin(width(), height()) / 2 - 28;
    const int innerR = outerR * 54 / 100;
    const int pullDist = 10;

    double total = (m_total > 0) ? m_total : 1;
    double startAngle = 90.0;   // 12 o'clock, going clockwise (negative spans)

    // ── Draw slices ───────────────────────────────────────────────────────────
    for (int i = 0; i < m_slices.size(); ++i) {
        const Slice &s   = m_slices[i];
        double       span = -360.0 * s.value / total;
        double       mid  = startAngle + span / 2.0;

        // Pull-out offset for hovered slice
        double offX = 0, offY = 0;
        if (i == m_hovered) {
            double rad = mid * M_PI / 180.0;
            offX = qCos(rad)  * pullDist;
            offY = -qSin(rad) * pullDist;
        }

        QRectF outerRect(cx - outerR + offX, cy - outerR + offY,
                         outerR * 2, outerR * 2);

        // Outer ring
        QPainterPath path;
        path.moveTo(cx + offX, cy + offY);
        path.arcTo(outerRect, startAngle, span);
        path.closeSubpath();

        QColor col = s.color;
        if (i == m_hovered) col = col.lighter(118);

        p.setBrush(col);
        p.setPen(QPen(Qt::white, 3));
        p.drawPath(path);

        // Percentage label on slice (only if wide enough)
        if (qAbs(span) > 20 && m_total > 0) {
            double midRad   = mid * M_PI / 180.0;
            double labelR   = (outerR + innerR) / 2.0;
            double lx = cx + offX + qCos(midRad) * labelR;
            double ly = cy + offY - qSin(midRad) * labelR;

            p.setPen(Qt::white);
            QFont lf; lf.setPointSize(9); lf.setBold(true);
            p.setFont(lf);
            QString pct = QString("%1%").arg(qRound(100.0 * s.value / total));
            p.drawText(QRectF(lx - 20, ly - 10, 40, 20), Qt::AlignCenter, pct);
        }

        startAngle += span;
    }

    // ── Donut hole ────────────────────────────────────────────────────────────
    p.setBrush(Qt::white);
    p.setPen(Qt::NoPen);
    p.drawEllipse(QPoint(cx, cy), innerR, innerR);

    // ── Center label ─────────────────────────────────────────────────────────
    if (!m_centerText.isEmpty()) {
        QFont cf; cf.setPointSize(24); cf.setBold(true);
        p.setFont(cf);
        p.setPen(C_BLUE_DK);
        p.drawText(QRect(cx - innerR, cy - innerR, innerR * 2, innerR * 2 - 10),
                   Qt::AlignCenter, m_centerText);

        QFont sf; sf.setPointSize(9);
        p.setFont(sf);
        p.setPen(C_GRAY);
        p.drawText(QRect(cx - innerR, cy + 12, innerR * 2, 20),
                   Qt::AlignCenter, "total");
    }

    // ── Legend ────────────────────────────────────────────────────────────────
    int legendY = height() - 36;
    int itemW   = width() / m_slices.size();

    QFont legFont; legFont.setPointSize(9);
    p.setFont(legFont);

    for (int i = 0; i < m_slices.size(); ++i) {
        const Slice &s = m_slices[i];
        int x = i * itemW + (itemW - 130) / 2;

        p.setBrush(s.color);
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(x, legendY, 14, 14, 3, 3);

        p.setPen(QColor("#2C3E50"));
        int pct = (m_total > 0) ? qRound(100.0 * s.value / m_total) : 0;
        p.drawText(x + 18, legendY, 120, 14,
                   Qt::AlignVCenter | Qt::AlignLeft,
                   QString("%1  (%2%)").arg(s.label).arg(pct));
    }
}

void DonutChartWidget::mouseMoveEvent(QMouseEvent *ev)
{
    const int cx = width()  / 2;
    const int cy = height() / 2 - 20;
    const int outerR = qMin(width(), height()) / 2 - 28;
    const int innerR = outerR * 54 / 100;

    double dx   = ev->x() - cx;
    double dy   = ev->y() - cy;
    double dist = qSqrt(dx * dx + dy * dy);

    if (dist < innerR || dist > outerR) {
        if (m_hovered != -1) { m_hovered = -1; update(); }
        return;
    }

    // Angle from positive-X axis, counter-clockwise (atan2 convention)
    double deg       = qAtan2(-dy, dx) * 180.0 / M_PI;
    // Convert to "clockwise degrees from 12 o'clock"
    double normAngle = fmod(90.0 - deg + 360.0, 360.0);

    double total = (m_total > 0) ? m_total : 1;
    double cursor = 0.0;
    int hov = -1;
    for (int i = 0; i < m_slices.size(); ++i) {
        double span = 360.0 * m_slices[i].value / total;
        if (normAngle >= cursor && normAngle < cursor + span) {
            hov = i;
            break;
        }
        cursor += span;
    }

    if (hov != m_hovered) {
        m_hovered = hov;
        update();
        if (hov >= 0) {
            const Slice &s = m_slices[hov];
            int pct = (m_total > 0) ? qRound(100.0 * s.value / m_total) : 0;
            QToolTip::showText(
                ev->globalPos(),
                QString("<b>%1</b><br>%2 pêcheurs — <b>%3%</b>")
                    .arg(s.label).arg(s.value).arg(pct));
        }
    }
}

void DonutChartWidget::leaveEvent(QEvent *)
{
    if (m_hovered != -1) { m_hovered = -1; update(); }
}

// ══════════════════════════════════════════════════════════════════════════════
//  AnimatedBarWidget
// ══════════════════════════════════════════════════════════════════════════════
AnimatedBarWidget::AnimatedBarWidget(QWidget *parent)
    : QWidget(parent)
{
    m_timer = new QTimer(this);
    m_timer->setInterval(12);   // ~83 fps
    connect(m_timer, &QTimer::timeout, this, &AnimatedBarWidget::tick);
}

void AnimatedBarWidget::setData(const QList<Bar> &bars, int total)
{
    m_bars  = bars;
    m_total = total;
    m_anim  = 0.0;
    update();
}

void AnimatedBarWidget::showEvent(QShowEvent *)
{
    m_anim = 0.0;
    m_timer->start();
}

void AnimatedBarWidget::tick()
{
    m_anim += 0.032;    // ~31 ticks → ~375 ms total
    if (m_anim >= 1.0) {
        m_anim = 1.0;
        m_timer->stop();
    }
    update();
}

void AnimatedBarWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    if (m_bars.isEmpty()) return;

    const int marginL  = 175;
    const int marginR  = 64;
    const int marginT  = 20;
    const int barH     = 46;
    const int gap      = 28;
    const int barAreaW = width() - marginL - marginR;

    int maxVal = 1;
    for (auto &b : m_bars) maxVal = qMax(maxVal, b.value);

    // Ease-out curve: anim² → snappy start, decelerates
    double eased = 1.0 - (1.0 - m_anim) * (1.0 - m_anim);

    QFont labelFont; labelFont.setPointSize(10);
    QFont valueFont; valueFont.setPointSize(10); valueFont.setBold(true);
    QFont pctFont;   pctFont.setPointSize(9);

    for (int i = 0; i < m_bars.size(); ++i) {
        const Bar &b = m_bars[i];
        int y        = marginT + i * (barH + gap);
        int filledW  = (maxVal > 0)
                          ? qRound(barAreaW * eased * b.value / maxVal)
                          : 0;

        // Track
        p.setBrush(QColor("#ECF0F1"));
        p.setPen(Qt::NoPen);
        p.drawRoundedRect(marginL, y, barAreaW, barH, 10, 10);

        // Filled bar with gradient
        if (filledW > 0) {
            QLinearGradient grad(marginL, 0, marginL + filledW, 0);
            grad.setColorAt(0, b.color.lighter(130));
            grad.setColorAt(1, b.color);
            p.setBrush(grad);
            p.drawRoundedRect(marginL, y, filledW, barH, 10, 10);

            // Subtle shine strip at top
            p.setBrush(QColor(255, 255, 255, 45));
            p.drawRoundedRect(marginL, y, filledW, barH / 2, 10, 10);
        }

        // Label (left side)
        p.setPen(QColor("#2C3E50"));
        p.setFont(labelFont);
        p.drawText(0, y, marginL - 10, barH,
                   Qt::AlignVCenter | Qt::AlignRight, b.label);

        // Count inside/outside bar
        if (m_anim > 0.4) {
            p.setFont(valueFont);
            bool inside  = filledW > 52;
            p.setPen(inside ? Qt::white : QColor("#2C3E50"));
            int cntX = inside
                           ? marginL + filledW - 38
                           : marginL + filledW + 8;
            p.drawText(cntX, y, 32, barH,
                       Qt::AlignVCenter | Qt::AlignLeft,
                       QString::number(b.value));
        }

        // Percentage (right side)
        if (m_anim > 0.6) {
            p.setFont(pctFont);
            p.setPen(QColor("#7F8C8D"));
            int pct = (m_total > 0) ? qRound(100.0 * b.value / m_total) : 0;
            p.drawText(marginL + barAreaW + 6, y, 54, barH,
                       Qt::AlignVCenter | Qt::AlignLeft,
                       QString("%1%").arg(pct));
        }
    }
}
