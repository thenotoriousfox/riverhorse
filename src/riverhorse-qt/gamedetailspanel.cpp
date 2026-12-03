// SPDX-FileCopyrightText: 2026 Riverhorse contributors
// SPDX-License-Identifier: GPL-3.0-only

#include "gamedetailspanel.h"
#include "gamelistmodel.h"
#include "qtutils.h"

#include "core/achievements.h"
#include "core/game_database.h"
#include "core/game_list.h"
#include "core/settings.h"
#include "core/system.h"

#include "common/file_system.h"

#include <QtCore/QDateTime>
#include <QtCore/QLocale>
#include <QtWidgets/QMenu>
#include <QtWidgets/QToolButton>

static constexpr int COVER_SIZE = 232;
static constexpr int MAX_LISTED_CHECKPOINTS = 2;
static constexpr qreal TITLE_FONT_SCALE = 1.25;
static constexpr qreal HEADING_FONT_SCALE = 0.85;
static constexpr qreal PLAY_FONT_SCALE = 1.2;
static constexpr qreal PLAY_HEIGHT_SCALE = 2.6;
static constexpr int PLAY_COLOR_DARKER_PERCENT = 125;

GameDetailsPanel::GameDetailsPanel(QWidget* parent) : QWidget(parent)
{
  m_ui.setupUi(this);
  m_ui.cover->setFixedSize(COVER_SIZE, COVER_SIZE);
  for (QLabel* label : {m_ui.details, m_ui.timePlayedLabel, m_ui.lastPlayedLabel, m_ui.compatibilityLabel,
                        m_ui.checkpointsHeading, m_ui.emptyLabel})
  {
    label->setForegroundRole(QPalette::PlaceholderText);
  }

  m_load_state_menu = new QMenu(this);
  m_ui.loadState->setMenu(m_load_state_menu);
  connect(m_load_state_menu, &QMenu::aboutToShow, this, [this]() {
    m_load_state_menu->clear();
    emit loadStateMenuRequested(m_load_state_menu);
  });

  connect(m_ui.play, &QPushButton::clicked, this, &GameDetailsPanel::playRequested);
  connect(m_ui.resume, &QPushButton::clicked, this, [this]() {
    const auto lock = GameList::GetLock();
    const GameList::Entry* entry = GameList::GetEntryForPath(m_entry_path);
    if (entry)
      emit stateRequested(QString::fromStdString(System::GetGameSaveStateFileName(entry->serial, -1)));
  });
  connect(m_ui.gameSettings, &QToolButton::clicked, this, &GameDetailsPanel::gameSettingsRequested);
  connect(m_ui.openFolder, &QToolButton::clicked, this, &GameDetailsPanel::openFolderRequested);

  updateFonts();
  updatePlayButtonPalette();
  setEntry(nullptr);
}

GameDetailsPanel::~GameDetailsPanel() = default;

void GameDetailsPanel::changeEvent(QEvent* event)
{
  QWidget::changeEvent(event);
  if (event->type() == QEvent::PaletteChange)
    updatePlayButtonPalette();
  else if (event->type() == QEvent::FontChange)
    updateFonts();
}

void GameDetailsPanel::updateFonts()
{
  QFont title_font = font();
  title_font.setBold(true);
  title_font.setPointSizeF(title_font.pointSizeF() * TITLE_FONT_SCALE);
  m_ui.title->setFont(title_font);

  QFont heading_font = font();
  heading_font.setBold(true);
  heading_font.setPointSizeF(heading_font.pointSizeF() * HEADING_FONT_SCALE);
  m_ui.checkpointsHeading->setFont(heading_font);

  QFont play_font = font();
  play_font.setBold(true);
  play_font.setPointSizeF(play_font.pointSizeF() * PLAY_FONT_SCALE);
  m_ui.play->setFont(play_font);
  const int play_text_height = QFontMetrics(play_font).height();
  m_ui.play->setIconSize(QSize(play_text_height, play_text_height));
  m_ui.play->setMinimumHeight(static_cast<int>(play_text_height * PLAY_HEIGHT_SCALE));
}

void GameDetailsPanel::updatePlayButtonPalette()
{
  QPalette play_palette = palette();
  play_palette.setColor(QPalette::Button, play_palette.color(QPalette::Highlight).darker(PLAY_COLOR_DARKER_PERCENT));
  play_palette.setColor(QPalette::ButtonText, play_palette.color(QPalette::HighlightedText));
  m_ui.play->setPalette(play_palette);
}

void GameDetailsPanel::setEntry(const GameList::Entry* entry)
{
  clearCheckpoints();
  m_ui.emptyLabel->setVisible(!entry);
  m_ui.content->setVisible(entry != nullptr);
  if (!entry)
  {
    m_entry_path.clear();
    m_has_resume_state = false;
    m_has_load_states = false;
    updateStateButtons();
    return;
  }

  if (m_entry_path != entry->path)
  {
    m_entry_path = entry->path;
    m_ui.cover->clear();
  }
  QtUtils::LoadCoverPixmapForEntry(entry, QSize(COVER_SIZE, COVER_SIZE), QtUtils::GetDevicePixelRatioForWidget(this),
                                   this, [this, path = entry->path](const QPixmap& pixmap) {
                                     if (m_entry_path == path)
                                       m_ui.cover->setPixmap(pixmap);
                                   });
  m_ui.title->setText(QString::fromStdString(entry->title));

  QStringList details;
  if (!entry->serial.empty())
    details.append(QString::fromStdString(entry->serial));
  details.append(QString::fromUtf8(Settings::GetDiscRegionName(entry->region)));
  if (!entry->genre.empty())
    details.append(QString::fromStdString(entry->genre));
  if (entry->release_date != 0)
  {
    details.append(QString::number(
      QDateTime::fromSecsSinceEpoch(static_cast<qint64>(entry->release_date), QTimeZone::UTC).date().year()));
  }
  m_ui.details->setText(details.join(QStringLiteral(" · ")));

  m_ui.timePlayed->setText((entry->total_played_time > 0) ? GameListModel::formatTimespan(entry->total_played_time) :
                                                            tr("None"));
  m_ui.lastPlayed->setText(QtUtils::StringViewToQString(GameList::FormatTimestamp(entry->last_played_time)));
  m_ui.compatibility->setPixmap(QtUtils::GetIconForCompatibility(entry->compatibility).pixmap(96, 24));
  m_ui.compatibility->setToolTip(
    QString::fromUtf8(GameDatabase::GetCompatibilityRatingDisplayName(entry->compatibility)));

  const bool has_states = !entry->IsDiscSet() && !entry->serial.empty();
  m_has_resume_state = false;
  m_has_load_states = false;
  if (has_states)
  {
    for (const SaveStateInfo& ssi : System::GetAvailableSaveStates(entry->serial.c_str()))
    {
      if (ssi.global)
        continue;
      if (ssi.slot < 0)
        m_has_resume_state = true;
      else
        m_has_load_states = true;
    }

    const std::vector<SaveStateInfo> checkpoints = System::GetCheckpoints(entry->serial);
    m_has_load_states |= !checkpoints.empty();
    for (size_t i = 0; i < std::min(checkpoints.size(), static_cast<size_t>(MAX_LISTED_CHECKPOINTS)); i++)
    {
      const QDateTime timestamp = QDateTime::fromSecsSinceEpoch(static_cast<qint64>(checkpoints[i].timestamp));
      QToolButton* button = new QToolButton(m_ui.content);
      button->setText(tr("After in-game save\n%1").arg(QLocale().toString(timestamp, QLocale::ShortFormat)));
      button->setIcon(QIcon::fromTheme(QStringLiteral("save-3-line")));
      button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
      button->setAutoRaise(true);
      button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
      connect(button, &QToolButton::clicked, this,
              [this, path = QString::fromStdString(checkpoints[i].path)]() { emit stateRequested(path); });
      m_ui.checkpointsLayout->addWidget(button);
    }
  }

  m_ui.resume->setVisible(has_states);
  m_ui.loadState->setVisible(has_states);
  m_ui.checkpointsHeading->setVisible(m_ui.checkpointsLayout->count() > 0);
  m_ui.gameSettings->setVisible(!entry->IsDiscSet());
  m_ui.openFolder->setVisible(!entry->IsDiscSet());
  updateStateButtons();
}

void GameDetailsPanel::setStatesEnabled(bool enabled)
{
  m_states_enabled = enabled;
  updateStateButtons();
}

void GameDetailsPanel::updateStateButtons()
{
  const bool allowed = m_states_enabled && !Achievements::IsHardcoreModeActive();
  m_ui.resume->setEnabled(allowed && m_has_resume_state);
  m_ui.loadState->setEnabled(allowed && m_has_load_states);
  for (int i = 0; i < m_ui.checkpointsLayout->count(); i++)
    m_ui.checkpointsLayout->itemAt(i)->widget()->setEnabled(allowed);
}

void GameDetailsPanel::clearCheckpoints()
{
  while (QLayoutItem* item = m_ui.checkpointsLayout->takeAt(0))
  {
    delete item->widget();
    delete item;
  }
}
