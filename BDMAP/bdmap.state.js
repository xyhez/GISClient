// 全局命名空间与共享状态
(function(global){
  if (!global.BDMAP) { global.BDMAP = {}; }

  const state = {
    map: null,
    scaleCtrl: null,
    distanceTool: null,
    mapClickHandler: null,
    polygonIdCounter: 1,
    markerIdCounter: 1,
    polygonMap: new Map(),
    polygonInfoMap: new Map(),
    markerMap: new Map(),
    isCoordPickMode: false,
    sharedInfoWindow: null,
    sharedLabel: null,
    lastCoordSentAt: 0,
    suppressNextMapClickHide: false,
    COORD_REPORT_INTERVAL_MS: 80,
    PERF_SAFE_MODE: false,
    ENABLE_INFO_WINDOW: false,
    ENABLE_LABEL_INFO: true
  };

  global.BDMAP.state = state;
})(window);


