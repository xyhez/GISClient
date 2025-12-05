(function(global){
  const S = global.BDMAP.state;
  const U = global.BDMAP.utils;
  const H = global.BDMAP.handlers;

  function initMap(){
    S.map = new BMapGL.Map("allmap");
    var point = new BMapGL.Point(116.404, 39.915);
    S.map.centerAndZoom(point, 3);
    S.map.enableScrollWheelZoom(true);
    S.map.enableDoubleClickZoom(true);
    if (!S.PERF_SAFE_MODE) { S.map.enableKeyboard(true); S.map.enableInertialDragging(true); S.map.enableContinuousZoom(true); }
    S.map.setMapType(BMAP_EARTH_MAP);
    requestAnimationFrame(function(){
      S.scaleCtrl = new BMapGL.ScaleControl();
      S.map.addControl(S.scaleCtrl);
    });
    S.map.addEventListener('click', function(){ if (S.suppressNextMapClickHide) { S.suppressNextMapClickHide = false; return; } U.hideSharedInfo(); });
  }

  function initChannel(){
    try {
      if (!(global.qt && qt.webChannelTransport)) return;
      new QWebChannel(qt.webChannelTransport, ch => {
        global.bridge = ch.objects.bridge;
        global.bridge.toWeb.connect(H.handleMessage);
        global.bridge.fromWeb("HTML 已加载完成");
      });
    } catch (err) {
      console.warn('初始化通道失败:', err && err.message);
    }
  }

  global.BDMAP.init = { initMap, initChannel };

})(window);


