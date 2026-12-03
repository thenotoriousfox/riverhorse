// SPDX-FileCopyrightText: 2026 Riverhorse contributors
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ui_gamedetailspanel.h"

#include <string>

class QMenu;

namespace GameList {
struct Entry;
}

class GameDetailsPanel final : public QWidget
{
  Q_OBJECT

public:
  explicit GameDetailsPanel(QWidget* parent = nullptr);
  ~GameDetailsPanel() override;

  const std::string& getEntryPath() const { return m_entry_path; }

  void setEntry(const GameList::Entry* entry);

  void setStatesEnabled(bool enabled);

Q_SIGNALS:
  void playRequested();
  void stateRequested(const QString& state_path);
  void loadStateMenuRequested(QMenu* menu);
  void gameSettingsRequested();
  void openFolderRequested();

protected:
  void changeEvent(QEvent* event) override;

private:
  void updateFonts();
  void updatePlayButtonPalette();
  void updateStateButtons();
  void clearCheckpoints();

  Ui::GameDetailsPanel m_ui;
  QMenu* m_load_state_menu = nullptr;

  std::string m_entry_path;
  bool m_states_enabled = true;
  bool m_has_resume_state = false;
  bool m_has_load_states = false;
};
