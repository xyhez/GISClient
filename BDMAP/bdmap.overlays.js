(function(global){
  const S = global.BDMAP.state;
  const U = global.BDMAP.utils;

  function attachInfoWindow(rec){
    if (!rec || !rec.marker) return;
    rec.marker.addEventListener('click', function(e){
      if (typeof e.stopPropagation === 'function') { e.stopPropagation(); }
      if (e && e.domEvent && typeof e.domEvent.stopPropagation === 'function') { e.domEvent.stopPropagation(); }
      U.showInfoForRecord(rec);
    });
  }

  function attachPolygonInfo(polygon, id){
    if (!polygon) return;
    polygon.addEventListener('click', function(e){
      if (typeof e.stopPropagation === 'function') { e.stopPropagation(); }
      if (e && e.domEvent && typeof e.domEvent.stopPropagation === 'function') { e.domEvent.stopPropagation(); }
      const pt = U.normalizeEventPoint(e);
      U.showInfoForPolygon(id, pt);
    });
  }

  function addOrUpdateMarker(id, lng, lat, remark, mode){
    const idKey = Number.isFinite(Number(id)) ? Number(id) : id;
    if (mode === 'overwrite' && S.markerMap.has(idKey)) {
      const old = S.markerMap.get(idKey);
      if (old && old.marker) { S.map.removeOverlay(old.marker); }
      S.markerMap.delete(idKey);
    }
    if (mode === 'skip' && S.markerMap.has(idKey)) return false;
    const marker = new BMapGL.Marker(new BMapGL.Point(lng, lat));
    marker._id = idKey;
    S.map.addOverlay(marker);
    const rec = { marker, lng, lat, remark: remark || "" };
    S.markerMap.set(idKey, rec);
    attachInfoWindow(rec);
    if (typeof idKey === 'number' && Number.isFinite(idKey) && S.markerIdCounter <= idKey) S.markerIdCounter = idKey + 1;
    if (global.bridge && typeof global.bridge.fromWeb === 'function') {
      global.bridge.fromWeb({ type: "point", id: idKey, lng, lat, remark: remark || "" });
    }
    return true;
  }

  function addOrUpdatePolygon(id, swlng, swlat, nelng, nelat, remark, mode){
    const idKey = Number.isFinite(Number(id)) ? Number(id) : id;
    if (mode === 'overwrite' && S.polygonMap.has(idKey)) {
      const old = S.polygonMap.get(idKey);
      if (old) { S.map.removeOverlay(old); }
      S.polygonMap.delete(idKey);
      S.polygonInfoMap.delete(idKey);
    }
    if (mode === 'skip' && S.polygonMap.has(idKey)) return false;
    const polygon = new BMapGL.Polygon([
      new BMapGL.Point(swlng, swlat),
      new BMapGL.Point(swlng, nelat),
      new BMapGL.Point(nelng, nelat),
      new BMapGL.Point(nelng, swlat)
    ], { strokeColor: "#0A3D91", strokeWeight: 2, strokeOpacity: .9, fillColor: "#7FB3FF", fillOpacity: .5 });
    polygon._id = idKey;
    S.map.addOverlay(polygon);
    S.polygonMap.set(idKey, polygon);
    const polyInfo = { swlng, swlat, nelng, nelat, remark: remark || "" };
    polyInfo.infoWindow = new BMapGL.InfoWindow(U.buildRectInfoWindowContent(idKey, polyInfo), { width: 250, height: 100, title: "矩形区域" });
    S.polygonInfoMap.set(idKey, polyInfo);
    attachPolygonInfo(polygon, idKey);
    if (typeof idKey === 'number' && Number.isFinite(idKey) && S.polygonIdCounter <= idKey) S.polygonIdCounter = idKey + 1;
    if (global.bridge && typeof global.bridge.fromWeb === 'function') {
      global.bridge.fromWeb({ type: "rect", id: idKey, swlng, swlat, nelng, nelat, remark: remark || "" });
    }
    return true;
  }

  global.BDMAP.overlays = {
    attachInfoWindow,
    attachPolygonInfo,
    addOrUpdateMarker,
    addOrUpdatePolygon
  };
})(window);


