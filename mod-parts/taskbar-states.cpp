// Card 48: the one state machine for the dock's horizontal animation.
//
// There is exactly one clock: the pill's geometry animation (the numbers in `rigFrom*` / `rigTo*` /
// `rigStartMs` / `rigDurMs`, evaluated by DriveRigFrame in win-dock-mod.cpp). The pill, the widget
// panel, the RootGrid and the tray grid are all written absolutely once per displayed frame from
// that clock by the CompositionTarget::Rendering callback - the single writer. There are no
// per-carrier keyframe animations and no legacy pill timeline left in this struct.
//
// `rigFrom*` is what was on screen when the current segment started, `rigTo*` is that segment's
// model endpoint. While a segment runs, a newer model is only remembered in `rigPend*`; it starts
// its own segment after the current one finishes (merge: a running segment is never restarted).
struct TaskbarState {
  std::chrono::steady_clock::time_point lastApplyStyleTime{};
  struct Data {
    int childrenCount;
    int rightMostEdge;
    unsigned int childrenWidth;
  } lastTaskbarData{};
  unsigned int lastChildrenWidthTaskbar{0};
  unsigned int lastTrayFrameWidth{0};
  float lastTargetWidth{0};
  float initOffsetX{-1};
  bool wasOverflowing{false};
  float lastStartButtonXCalculated=0.0f;
  double widgetDefaultStart{0.0};
  double widgetDefaultStartKey{-1.0};
  float lastStartButtonXActual=0.0f;
  float lastRootWidth{0.0f};
  float lastTargetTaskFrameOffsetX{0.0f};
  float lastLeftMostEdgeTray{0};
  int lastRightMostEdgeTray{0};
  // A dock width far from the one in effect must hold for a moment before it is applied (the shell
  // briefly arranges the cluster across most of the taskbar while it rebuilds).
  double pendingDockWidth{0.0};
  std::chrono::steady_clock::time_point pendingDockSince{};
  int lastAppliedWidgetLeftmost{-1};
  // The tray's host Translation (cancels the repeater's composition offset for pointer input).
  winrt::weak_ref<FrameworkElement> translatedTrayHost;
  float nativeTrayTranslationX{0};
  float nativeTrayTranslationY{0};
  float nativeTrayTranslationZ{0};
  bool trayNativeCaptured{false};
  bool trayNativeStable{false};
  float appliedTrayTranslationX{0};
  // The inset the tray's paint surface omits relative to its layout (positive dip), carried on the
  // grid's RenderTransform Y.
  float trayPaintedInset{0};
  float appliedTrayRenderShiftX{0};
  bool hasTrayRenderShift{false};
  double lastMeasuredClusterWidth{0.0};
  // Absolute (root space) model target of the widget, exported from ComputeDockLayout.
  double widgetTargetAbs{0.0};
  // R27 vertical carrier targets measured on the last ApplyStyle. LayoutUpdated / startup Rendering
  // ticks re-assert only these Y values when the shell's first layout pushed a carrier off target.
  bool vAlignValid{false};
  double vAlignTargetRepeaterY{0.0};
  double vAlignTargetWidgetY{0.0};
  double vAlignTargetTrayGridY{0.0};
  double vAlignTargetTrayHostY{0.0};

  // ---- the single clock (rig) -------------------------------------------------------------------
  bool rigActive{false};      // a segment is on the Rendering clock right now
  int rigSegId{0};            // monotonic segment id for the per-frame `rig:` trace
  int64_t rigStartMs{0};
  // Set when a segment is armed at apply time; the first rendered frame stamps rigStartMs so the
  // 250 ms travel always starts on a displayed frame (rawP = 0) instead of at the apply timestamp.
  bool rigStartPending{false};
  int64_t rigDurMs{0};
  // Start values (what was on screen when the segment began) and endpoint values (this segment's
  // model), all interpolated on the same cubic-bezier(0.16,1,0.30,1) by DriveRigFrame.
  double rigFromLeft{0.0}, rigToLeft{0.0};
  double rigFromWidth{0.0}, rigToWidth{0.0};
  double rigFromPadding{0.0}, rigToPadding{0.0};
  double rigFromWidgetWidth{0.0}, rigToWidgetWidth{0.0};
  double rigFromWidgetGap{0.0}, rigToWidgetGap{0.0};
  double rigFromClusterWidth{0.0}, rigToClusterWidth{0.0};
  double rigFromClusterGap{0.0}, rigToClusterGap{0.0};
  double rigFromTrayWidth{0.0}, rigToTrayWidth{0.0};
  // Newest model that arrived while a segment runs (merge: applied after the segment lands).
  bool rigPending{false};
  double rigPendLeft{0.0}, rigPendWidth{0.0}, rigPendPadding{0.0}, rigPendWidgetWidth{0.0};
  double rigPendWidgetGap{0.0}, rigPendClusterWidth{0.0}, rigPendClusterGap{0.0}, rigPendTrayWidth{0.0};
  // Hover guard counters: applies that hit a running segment (hold, never restart) and applies that
  // were inside the dead zone (<1 dip) and wrote nothing.
  int rigHoldApplies{0};
  int rigSkipApplies{0};
  // Card 74 A': the dock's absolute horizontal anchor. rootShift(t) is derived from our own clock
  // (rigAnchorRootShift + clusterLeft(t) - rigAnchorClusterLeft) instead of the live layout, and the
  // per-child takeover targets are frozen against rigAnchorLayoutStart plus each child's layout
  // position relative to the start button. A shell re-arrangement that shifts the whole cluster no
  // longer moves the painted dock; only a real internal re-layout retargets a child.
  bool rigAnchorValid{false};
  double rigAnchorLayoutStart{0.0};
  double rigAnchorClusterLeft{0.0};
  double rigAnchorRootShift{0.0};
  int rigAnchorId{0};
  int64_t rigLastRetargetMs{0};
  int rigRetargetCount{0};
  // One settle frame after the shell's own 333 ms arrangement animation had time to land: the
  // painted children are compared against the live relative layout there, once per segment.
  int64_t rigSettleAtMs{0};
  bool rigSettleChecked{false};
  // Elements the rig writes. Captured before the first segment is armed.
  winrt::weak_ref<FrameworkElement> traceStartButton;
  winrt::weak_ref<FrameworkElement> traceRoot;
  winrt::weak_ref<FrameworkElement> traceWidgetPanel;
  winrt::weak_ref<FrameworkElement> traceWidgetHost;
  winrt::weak_ref<FrameworkElement> traceRootGrid;
  winrt::weak_ref<FrameworkElement> traceBackgroundFill;
  winrt::weak_ref<FrameworkElement> slideRepeater;
  winrt::weak_ref<FrameworkElement> slideTrayHost;
  winrt::weak_ref<FrameworkElement> slideTrayGrid;
  // Cluster membership for the per-child takeover (card 69), captured on every apply so the takeover
  // drives the same children the width measurement counted (IsClusterContentChild): the widget
  // button, the tray frame (its repeater host is excluded by containment) and the start button when
  // the shell gave it a section of its own.
  winrt::weak_ref<FrameworkElement> clusterWidgetButton;
  winrt::weak_ref<FrameworkElement> clusterTrayFrame;
  winrt::weak_ref<FrameworkElement> clusterExcludeButton;
  float repeaterNativeX{0.0f};
  bool repeaterNativeCaptured{false};
  // The fill's compositor objects are reused for the whole session (see win-dock-mod.cpp).
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry pillGeometry{nullptr};
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry pillBorderGeometry{nullptr};
  winrt::Windows::UI::Composition::ShapeVisual pillShapeVisual{nullptr};
  float pillCornerRadius{-1.0f};
  float pillBorderThickness{-1.0f};
  // Layout trace diagnostic (only while %TEMP%\windock-layout-trace exists).
  double traceClusterTailLayoutRight{0.0};
  double traceClusterTailPaintRight{0.0};
  double traceMeasuredClusterWidth{0.0};
  double traceModelDockWidth{0.0};
  double traceChevronLeft{0.0};
  double tracePillLeft{0.0};
  double tracePillRight{0.0};
  winrt::weak_ref<FrameworkElement> traceWidget;
  double traceWidgetTargetX{0.0};
};
static std::unordered_map<std::wstring, TaskbarState> g_taskbarStates;
