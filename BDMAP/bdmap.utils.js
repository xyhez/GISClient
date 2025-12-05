(function(global){
  const S = global.BDMAP.state;

  function setMarkersVisible(visible){
    S.markerMap.forEach(rec => { if (rec && rec.marker) { visible ? rec.marker.show() : rec.marker.hide(); } });
  }

  function buildInfoHtml(rec){
    const id = rec.marker && typeof rec.marker._id !== 'undefined' ? rec.marker._id : '';
    return "<div style='background: rgba(0,0,0,0.7); color:#fff; padding:6px 8px; border-radius:4px; font-size:12px; line-height:1.4;'>"+
      "<div><b>ID:</b> " + id + "</div>"+
      "<div><b>经度:</b> " + rec.lng + "</div>"+
      "<div><b>纬度:</b> " + rec.lat + "</div>"+
      "<div><b>备注:</b> " + (rec.remark || "") + "</div>"+
    "</div>";
  }

  function buildRectInfoWindowContent(id, info){
    return "<div style='font-size:12px;line-height:1.5;'>"+
      "<div><b>ID:</b> " + id + "</div>"+
      "<div><b>SW:</b> (" + info.swlng + ", " + info.swlat + ")</div>"+
      "<div><b>NE:</b> (" + info.nelng + ", " + info.nelat + ")</div>"+
      "<div><b>备注:</b> " + (info.remark || "") + "</div>"+
    "</div>";
  }

  function getSharedInfoWindow(){
    if (!S.sharedInfoWindow) {
      S.sharedInfoWindow = new BMapGL.InfoWindow('', { width: 260, height: 120, title: '', message: '' });
    }
    return S.sharedInfoWindow;
  }

  function getSharedLabel(){
    if (!S.sharedLabel) {
      S.sharedLabel = new BMapGL.Label('', { position: new BMapGL.Point(0,0) });
      S.sharedLabel.setStyle({ border: 'none', backgroundColor: 'transparent' });
      S.map.addOverlay(S.sharedLabel);
    }
    return S.sharedLabel;
  }

  function normalizeEventPoint(e){
    if (e && e.latlng && typeof e.latlng.lng === 'number' && typeof e.latlng.lat === 'number') {
      return new BMapGL.Point(e.latlng.lng, e.latlng.lat);
    }
    if (e && e.point && typeof e.point.lng === 'number' && typeof e.point.lat === 'number') {
      return e.point;
    }
    return null;
  }

  function showInfoForRecord(rec){
    if (!rec || !rec.marker) return;
    if (S.isCoordPickMode) return;
    S.suppressNextMapClickHide = true;
    if (S.ENABLE_LABEL_INFO) {
      const label = getSharedLabel();
      label.setContent(buildInfoHtml(rec));
      label.setPosition(rec.marker.getPosition());
      return;
    }
    if (S.ENABLE_INFO_WINDOW) {
      const infoWin = getSharedInfoWindow();
      infoWin.setTitle("标记点 " + rec.marker._id);
      infoWin.setContent(buildInfoHtml(rec));
      S.map.openInfoWindow(infoWin, rec.marker.getPosition());
    }
  }

  function showInfoForPolygon(id, clickPoint){
    if (S.isCoordPickMode) return;
    const rec = S.polygonInfoMap.get(id);
    const poly = S.polygonMap.get(id);
    if (!rec || !poly) return;
    S.suppressNextMapClickHide = true;
    let infoWin = rec.infoWindow;
    if (!infoWin) {
      infoWin = new BMapGL.InfoWindow(buildRectInfoWindowContent(id, rec), { width: 250, height: 100, title: "矩形区域" });
      rec.infoWindow = infoWin;
    }
    infoWin.setTitle("矩形区域");
    infoWin.setContent(buildRectInfoWindowContent(id, rec));
    let pt = null;
    if (clickPoint) {
      if (clickPoint instanceof BMapGL.Point) { pt = clickPoint; }
      else if (typeof clickPoint.lng === 'number' && typeof clickPoint.lat === 'number') { pt = new BMapGL.Point(clickPoint.lng, clickPoint.lat); }
    }
    if (!pt) { pt = new BMapGL.Point((rec.swlng+rec.nelng)/2,(rec.swlat+rec.nelat)/2); }
    S.map.openInfoWindow(infoWin, pt);
  }

  function hideSharedInfo(){
    if (S.sharedLabel) { S.sharedLabel.setContent(''); }
    try { S.map.closeInfoWindow && S.map.closeInfoWindow(); } catch(_) {}
  }

  global.BDMAP.utils = {
    setMarkersVisible,
    buildInfoHtml,
    buildRectInfoWindowContent,
    getSharedInfoWindow,
    getSharedLabel,
    normalizeEventPoint,
    showInfoForRecord,
    showInfoForPolygon,
    hideSharedInfo
  };
})(window);


