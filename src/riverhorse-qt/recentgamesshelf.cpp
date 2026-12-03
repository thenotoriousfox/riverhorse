// SPDX-FileCopyrightText: 2026 Riverhorse contributors
// SPDX-License-Identifier: GPL-3.0-only

#include "recentgamesshelf.h"
#include "gamelistmodel.h"
#include "qthost.h"
#include "qtutils.h"

#include "core/achievements.h"
#include "core/game_card.h"
#include "core/game_list.h"
#include "core/system.h"

#include "common/file_system.h"

#include <QtGui/QMouseEvent>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>

#include <algorithm>
#include <vector>

static constexpr int CARD_COVER_SIZE = 56;

namespace {
class RecentGameCard final : public QFrame
{
public:
  RecentGameCard(const GameList::Entry* entry, RecentGamesShelf* shelf)
    : QFrame(shelf), m_shelf(shelf), m_path(QString::fromStdString(entry->path))
  {
    setFrameShape(QFrame::StyledPanel);
    setBackgroundRole(QPalette::AlternateBase);
    setAutoFillBackground(true);
    setCursor(Qt::PointingHandCursor);
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);

    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setContentsMargins(6, 6, 6, 6);
    layout->setSpacing(8);

    QLabel* cover = new QLabel(this);
    cover->setFixedSize(CARD_COVER_SIZE, CARD_COVER_SIZE);
    cover->setAlignment(Qt::AlignCenter);
    QtUtils::LoadCoverPixmapForEntry(entry, QSize(CARD_COVER_SIZE, CARD_COVER_SIZE),
                                     QtUtils::GetDevicePixelRatioForWidget(shelf), cover,
                                     [cover](const QPixmap& pixmap) { cover->setPixmap(pixmap); });
    layout->addWidget(cover);

    QVBoxLayout* text_layout = new QVBoxLayout();
    text_layout->setSpacing(2);
    m_title = new QLabel(this);
    QFont title_font = m_title->font();
    title_font.setBold(true);
    m_title->setFont(title_font);
    m_title_text = QtUtils::StringViewToQString(GameCard::GetDisplayTitle(entry->title));
    m_title->setToolTip(QString::fromStdString(entry->title));
    text_layout->addWidget(m_title);

    QLabel* meta = new QLabel(this);
    meta->setForegroundRole(QPalette::PlaceholderText);
    QString meta_text = QtUtils::StringViewToQString(GameList::FormatTimestamp(entry->last_played_time));
    if (entry->total_played_time > 0)
      meta_text = QStringLiteral("%1 · %2").arg(meta_text).arg(GameListModel::formatTimespan(entry->total_played_time));
    meta->setText(meta_text);
    text_layout->addWidget(meta);

    m_has_resume_state = !entry->serial.empty() && !entry->IsDiscSet() &&
                         FileSystem::FileExists(System::GetGameSaveStateFileName(entry->serial, -1).c_str());
    m_action = new QPushButton(this);
    m_action->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Fixed);
    connect(m_action, &QPushButton::clicked, shelf, [this]() {
      if (m_resume_shown)
        emit m_shelf->resumeRequested(m_path);
      else
        emit m_shelf->playRequested(m_path);
    });
    text_layout->addWidget(m_action);
    text_layout->addStretch(1);
    layout->addLayout(text_layout, 1);
  }

  void setStatesEnabled(bool enabled)
  {
    m_resume_shown = m_has_resume_state && enabled;
    m_action->setText(m_resume_shown ? RecentGamesShelf::tr("Resume") : RecentGamesShelf::tr("Play"));
    m_action->setIcon(QIcon::fromTheme(m_resume_shown ? QStringLiteral("history-line") : QStringLiteral("play-line")));
  }

protected:
  void resizeEvent(QResizeEvent* event) override
  {
    QFrame::resizeEvent(event);
    m_title->setText(m_title->fontMetrics().elidedText(m_title_text, Qt::ElideRight, m_title->width()));
  }

  void mousePressEvent(QMouseEvent* event) override
  {
    if (event->button() == Qt::LeftButton)
      emit m_shelf->gameSelected(m_path);
    QFrame::mousePressEvent(event);
  }

  void mouseDoubleClickEvent(QMouseEvent* event) override
  {
    if (event->button() == Qt::LeftButton)
      emit m_shelf->playRequested(m_path);
    QFrame::mouseDoubleClickEvent(event);
  }

private:
  RecentGamesShelf* m_shelf;
  QLabel* m_title = nullptr;
  QPushButton* m_action = nullptr;
  QString m_path;
  QString m_title_text;
  bool m_has_resume_state = false;
  bool m_resume_shown = false;
};
} // namespace

RecentGamesShelf::RecentGamesShelf(QWidget* parent) : QWidget(parent)
{
  QVBoxLayout* layout = new QVBoxLayout(this);
  layout->setContentsMargins(8, 6, 8, 8);
  layout->setSpacing(6);

  QHBoxLayout* header = new QHBoxLayout();
  m_heading = new QLabel(tr("Continue Playing"), this);
  QFont heading_font = m_heading->font();
  heading_font.setBold(true);
  m_heading->setFont(heading_font);
  header->addWidget(m_heading);
  header->addStretch(1);
  m_toggle = new QToolButton(this);
  m_toggle->setAutoRaise(true);
  m_toggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
  connect(m_toggle, &QToolButton::clicked, this, [this]() {
    setCollapsed(!m_collapsed);
    Host::SetBaseBoolSettingValue("UI", "GameListShowRecentGames", !m_collapsed);
    Host::CommitBaseSettingChanges();
  });
  header->addWidget(m_toggle);
  layout->addLayout(header);

  m_cards = new QWidget(this);
  m_cards_layout = new QGridLayout(m_cards);
  m_cards_layout->setContentsMargins(0, 0, 0, 0);
  m_cards_layout->setSpacing(8);
  for (int column = 0; column < MAX_GAMES; column++)
    m_cards_layout->setColumnStretch(column, 1);
  layout->addWidget(m_cards);

  QFrame* separator = new QFrame(this);
  separator->setFrameShape(QFrame::HLine);
  separator->setFrameShadow(QFrame::Sunken);
  layout->addWidget(separator);

  setCollapsed(!Host::GetBaseBoolSettingValue("UI", "GameListShowRecentGames", true));
  setVisible(false);
}

RecentGamesShelf::~RecentGamesShelf() = default;

void RecentGamesShelf::setCollapsed(bool collapsed)
{
  m_collapsed = collapsed;
  m_cards->setVisible(!collapsed);
  m_toggle->setText(collapsed ? tr("Show") : tr("Hide"));
  m_toggle->setIcon(QIcon::fromTheme(collapsed ? QStringLiteral("arrow-down-line") : QStringLiteral("arrow-up-line")));
}

void RecentGamesShelf::clearCards()
{
  while (QLayoutItem* item = m_cards_layout->takeAt(0))
  {
    delete item->widget();
    delete item;
  }
}

void RecentGamesShelf::refresh(bool merge_disc_sets)
{
  clearCards();

  const auto lock = GameList::GetLock();
  std::vector<const GameList::Entry*> played;
  for (u32 i = 0; i < GameList::GetEntryCount(); i++)
  {
    const GameList::Entry* entry = GameList::GetEntryByIndex(i);
    if (entry->last_played_time > 0 && GameList::IsEntryListed(entry, merge_disc_sets))
      played.push_back(entry);
  }

  const size_t count = std::min(played.size(), static_cast<size_t>(MAX_GAMES));
  std::partial_sort(
    played.begin(), played.begin() + count, played.end(),
    [](const GameList::Entry* a, const GameList::Entry* b) { return a->last_played_time > b->last_played_time; });

  m_paths.clear();
  for (size_t i = 0; i < count; i++)
  {
    m_paths.append(QString::fromStdString(played[i]->path));
    RecentGameCard* card = new RecentGameCard(played[i], this);
    card->setStatesEnabled(areStatesAllowed());
    m_cards_layout->addWidget(card, 0, static_cast<int>(i));
  }

  setVisible(count > 0);
}

void RecentGamesShelf::setStatesEnabled(bool enabled)
{
  m_states_enabled = enabled;
  for (int i = 0; i < m_cards_layout->count(); i++)
    static_cast<RecentGameCard*>(m_cards_layout->itemAt(i)->widget())->setStatesEnabled(areStatesAllowed());
}

bool RecentGamesShelf::areStatesAllowed() const
{
  return m_states_enabled && !Achievements::IsHardcoreModeActive();
}
