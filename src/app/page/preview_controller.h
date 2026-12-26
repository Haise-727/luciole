#pragma once

#include "browser/directory_model.h"
#include "render/scene/node.h"

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <utility>

namespace luciole {
  class BrowserController;
  class FileIconCache;
  class PreviewService;
  class ThumbnailService;
} // namespace luciole

struct KeyboardEvent;
class ApplicationChooserController;
class FilePreviewView;
class PageContext;
class RenderContext;

// File preview: the preview pane beside the file list and the quick preview dialog.
class PreviewController {
public:
  PreviewController(
      PageContext& page, luciole::PreviewService& preview, luciole::ThumbnailService& thumbnails,
      luciole::FileIconCache& icons, RenderContext& renderer, ApplicationChooserController& applications
  );

  // Asks the preview service for the selected item at the size the pane or popup shows it.
  void sync();
  void showQuickPreview();
  bool selectionKey(const KeyboardEvent& event);
  bool quickPreviewExpanded() const;
  // Keyboard hook in BrowserPage::keyboard() while the popup is shown: the quick preview closes and steps through
  // items.
  bool quickPreviewKey(const KeyboardEvent& event);
  // Layout hook in BrowserPage::prepare(): shows and arranges the pane when `show`, hides it otherwise.
  void layoutPane(bool show);
  // Preview on hover: while `follow` is set the pane previews the entry last hovered instead of the selection. The
  // pointer leaving an entry does not clear it, so the gap between two tiles causes no flicker.
  // nullopt (a click on empty space) forgets it.
  // `column` names the Column view column the entry is in; nullopt means the page's own file list.
  void setHovered(std::optional<luciole::EntryId> id, std::optional<std::uint64_t> column = std::nullopt);
  // Finds an open column's browser, returns nullptr once the column is gone.
  void setColumnResolver(std::function<luciole::BrowserController*(std::uint64_t)> resolver) {
    m_column = std::move(resolver);
  }
  void setFollowHover(bool follow) { m_follow = follow; }
  // BrowserPage::deactivate(): hides the pane and clears its image.
  void hidePane();
  // Dialog frame hook, before the dialog measures itself: sizes and syncs the quick preview.
  void layoutQuickPreview();

  // Pane rectangle the workspace reserves; empty while no pane fits.
  const std::optional<LayoutRect>& bounds() const { return m_bounds; }
  void setBounds(std::optional<LayoutRect> bounds) { m_bounds = bounds; }

private:
  // The browser holding the hovered entry or nullptr once its column is gone.
  luciole::BrowserController* hoveredBrowser() const;
  // The type label of `entry` from whichever folder holds it.
  std::string typeLabel(const luciole::DirectoryEntry& entry) const;
  void openPreviewed(bool with);
  void toggleQuickPreviewExpanded();
  std::unique_ptr<FilePreviewView> makeView(bool quick);
  // The quick preview's content size within the window.
  std::pair<float, float> quickPreviewSize() const;

  PageContext& m_page;
  luciole::PreviewService& m_preview;
  luciole::ThumbnailService& m_thumbnails;
  luciole::FileIconCache& m_icons;
  RenderContext& m_renderer;
  ApplicationChooserController& m_applications;
  FilePreviewView* m_view = nullptr;
  FilePreviewView* m_quickPreview = nullptr;
  bool m_expandQuickPreview = false;
  std::optional<LayoutRect> m_bounds;
  // Ids repeat from folder to folder so the hovered file is checked by location too.
  std::optional<luciole::EntryId> m_hovered;
  std::optional<luciole::Location> m_hoveredLocation;
  std::optional<std::uint64_t> m_hoveredColumn;
  std::function<luciole::BrowserController*(std::uint64_t)> m_column;
  bool m_follow = false;
  std::shared_ptr<int> m_lifetime = std::make_shared<int>(0);
};
