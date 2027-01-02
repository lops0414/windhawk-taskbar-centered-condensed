// Single-clock dock state (Card 48): all horizontal carriers are driven from the pill's
// rigFrom*/rigTo*/rigStartMs/rigDurMs timeline on CompositionTarget::Rendering.
struct TaskbarState {
  std::chrono::steady_clock::time_point lastApplyStyleTime{};
  unsigned int lastChildrenWidthTaskbar{0};
  unsigned int lastTrayFrameWidth{0};
  float lastTargetWidth{0};
  bool wasOverflowing{false};
  float lastRootWidth{0.0f};
  float lastLeftMostEdgeTray{0};
  int lastRightMostEdgeTray{0};
  double pendingDockWidth{0.0};
  std::chrono::steady_clock::time_point pendingDockSince{};
  int lastAppliedWidgetLeftmost{-1};

  // Tray host Translation & detached paint surface RenderTransform Y.
  winrt::weak_ref<FrameworkElement> translatedTrayHost;
  float nativeTrayTranslationX{0};
  float nativeTrayTranslationY{0};
  float nativeTrayTranslationZ{0};
  bool trayNativeCaptured{false};
  bool trayNativeStable{false};
  float appliedTrayTranslationX{0};
  float trayPaintedInset{0};
  double lastMeasuredClusterWidth{0.0};

  // R27 vertical carrier targets measured on ApplyStyle.
  bool vAlignValid{false};
  double vAlignTargetRepeaterY{0.0};
  double vAlignTargetWidgetY{0.0};
  double vAlignTargetTrayGridY{0.0};
  double vAlignTargetTrayHostY{0.0};

  // Single clock (rig) state.
  bool rigActive{false};
  int rigSegId{0};
  int64_t rigStartMs{0};
  bool rigStartPending{false};
  int64_t rigDurMs{0};
  double rigFromLeft{0.0}, rigToLeft{0.0};
  double rigFromWidth{0.0}, rigToWidth{0.0};
  double rigFromPadding{0.0}, rigToPadding{0.0};
  double rigFromWidgetWidth{0.0}, rigToWidgetWidth{0.0};
  double rigFromWidgetGap{0.0}, rigToWidgetGap{0.0};
  double rigFromClusterWidth{0.0}, rigToClusterWidth{0.0};
  double rigFromClusterGap{0.0}, rigToClusterGap{0.0};
  double rigFromTrayWidth{0.0}, rigToTrayWidth{0.0};
  bool rigToWidgetLeftmost{false};
  bool rigToWidgetPresent{false};
  bool rigPending{false};
  double rigPendLeft{0.0}, rigPendWidth{0.0}, rigPendPadding{0.0}, rigPendWidgetWidth{0.0};
  double rigPendWidgetGap{0.0}, rigPendClusterWidth{0.0}, rigPendClusterGap{0.0}, rigPendTrayWidth{0.0};
  bool rigPendWidgetLeftmost{false};
  bool rigPendWidgetPresent{false};
  int rigHoldApplies{0};
  int rigSkipApplies{0};
  int64_t rigLastRenderMs{0};

  // Weak references to live XAML elements driven by the rig.
  winrt::weak_ref<FrameworkElement> traceStartButton;
  winrt::weak_ref<FrameworkElement> traceRoot;
  winrt::weak_ref<FrameworkElement> traceWidgetPanel;
  winrt::weak_ref<FrameworkElement> traceWidgetHost;
  winrt::weak_ref<FrameworkElement> traceRootGrid;
  winrt::weak_ref<FrameworkElement> traceBackgroundFill;
  winrt::weak_ref<FrameworkElement> slideRepeater;
  winrt::weak_ref<FrameworkElement> slideTrayFrame;
  winrt::weak_ref<FrameworkElement> slideTrayHost;
  winrt::weak_ref<FrameworkElement> slideTrayGrid;
  winrt::weak_ref<FrameworkElement> clusterWidgetButton;
  winrt::weak_ref<FrameworkElement> clusterTrayFrame;
  winrt::weak_ref<FrameworkElement> clusterExcludeButton;

  // Per-child horizontal tracking & overflow clip (preserves entrance/exit animations and R22).
  struct ClusterChildTrack {
    double lastActualX{0.0};
    double lastScreenX{0.0};
    bool settledLive{false};
    bool exiting{false};
    double exitScreenX{0.0};
    int64_t exitStartMs{0};
    bool clipped{false};
    winrt::weak_ref<FrameworkElement> element;
    winrt::Windows::UI::Composition::CompositionClip savedClip{nullptr};
    void* ownedClipAbi{nullptr};
  };
  std::unordered_map<void*, ClusterChildTrack> clusterChildTracks;
  std::unordered_map<void*, bool> ownedClipAbis;
  bool hasClippedClusterChild{false};

  // Styling generation cache: skip redundant XAML/Compositor writes on unchanged elements.
  std::unordered_map<void*, uint64_t> styledElementGen;
  std::unordered_map<void*, bool> dividerAttached;
  uint64_t acrylicAppliedGen{0};

  // Reused pill compositor objects.
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry pillGeometry{nullptr};
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry pillBorderGeometry{nullptr};
  winrt::Windows::UI::Composition::ShapeVisual pillShapeVisual{nullptr};
  float pillCornerRadius{-1.0f};
  float pillBorderThickness{-1.0f};

  // Taskbar hit-test window region matching the drawn pill.
  HWND hitRgnHwnd{nullptr};
  bool hitRgnApplied{false};
  RECT hitRgnRect{};
  int hitRgnDiam{0};
  double pillLocalTopDip{0.0};
};
static std::unordered_map<std::wstring, TaskbarState> g_taskbarStates;
