// SPDX-FileCopyrightText: 2026 Riverhorse contributors
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <QtWidgets/QWidget>

class QGridLayout;
class QLabel;
class QToolButton;

class RecentGamesShelf final : public QWidget
{
  Q_OBJECT

public:
  static constexpr int MAX_GAMES = 4;

  explicit RecentGamesShelf(QWidget* parent = nullptr);
  ~RecentGamesShelf() override;

  void refresh(bool merge_disc_sets);
  void setStatesEnabled(bool enabled);

  QString getMostRecentPath() const { return m_paths.value(0); }
  bool isShowingGame(const QString& path) const { return m_paths.contains(path); }

Q_SIGNALS:
  void gameSelected(const QString& path);
  void playRequested(const QString& path);
  void resumeRequested(const QString& path);

private:
  void setCollapsed(bool collapsed);
  void clearCards();
  bool areStatesAllowed() const;

  QLabel* m_heading = nullptr;
  QToolButton* m_toggle = nullptr;
  QWidget* m_cards = nullptr;
  QGridLayout* m_cards_layout = nullptr;
  QStringList m_paths;
  bool m_collapsed = false;
  bool m_states_enabled = true;
};
