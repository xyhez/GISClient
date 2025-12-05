(function(global){
  const S = global.BDMAP.state;
  const U = global.BDMAP.utils;
  const O = global.BDMAP.overlays;
  const T = global.BDMAP.tools;

  const messageHandlers = {
    single_point: function(jsonMsg){
      const idNum = Number(jsonMsg && jsonMsg.id);
      if (!Number.isFinite(idNum)) { console.warn('single_point 缺少有效 id'); return; }
      const lng = Number(jsonMsg && jsonMsg.lng);
      const lat = Number(jsonMsg && jsonMsg.lat);
      if (!Number.isFinite(lng) || !Number.isFinite(lat)) { console.warn('single_point 缺少有效经纬度'); return; }
      O.addOrUpdateMarker(idNum, lng, lat, jsonMsg.remark || "单点标记", 'skip');
    },
    drawRect: function(jsonMsg){
      const idNum = Number(jsonMsg && jsonMsg.id);
      if (!Number.isFinite(idNum)) { console.warn('drawRect 缺少有效 id'); return; }
      const swlng = Number(jsonMsg && jsonMsg.swlng);
      const swlat = Number(jsonMsg && jsonMsg.swlat);
      const nelng = Number(jsonMsg && jsonMsg.nelng);
      const nelat = Number(jsonMsg && jsonMsg.nelat);
      if (!Number.isFinite(swlng) || !Number.isFinite(swlat) || !Number.isFinite(nelng) || !Number.isFinite(nelat)) { console.warn('drawRect 缺少有效矩形坐标'); return; }
      O.addOrUpdatePolygon(idNum, swlng, swlat, nelng, nelat, jsonMsg.remark || "标记矩形区域", 'skip');
    },
    movetocentor: function(jsonMsg){
      const lng = Number(jsonMsg && jsonMsg.lng);
      const lat = Number(jsonMsg && jsonMsg.lat);
      if (!Number.isFinite(lng) || !Number.isFinite(lat)) { console.warn('movetocentor 缺少有效经纬度'); return; }
      S.map.centerAndZoom(new BMapGL.Point(lng, lat), S.map.getMaxZoom());
    },
    cityname: function(jsonMsg){ S.map.centerAndZoom(jsonMsg.cityname,15); },
    onclickgetcoord: function(jsonMsg){
      if (S.mapClickHandler) return;
      S.isCoordPickMode = true;
      S.map.setDefaultCursor && S.map.setDefaultCursor('crosshair');
      try { U.hideSharedInfo(); } catch(_) {}
      U.setMarkersVisible(false);
      S.map.disableInertialDragging();
      S.map.disableContinuousZoom();
      S.mapClickHandler = function(e){
        const lng = e.latlng.lng; const lat = e.latlng.lat;
        const now = performance.now ? performance.now() : Date.now();
        if (now - S.lastCoordSentAt < S.COORD_REPORT_INTERVAL_MS) { return; }
        S.lastCoordSentAt = now;
        requestAnimationFrame(() => {
          if (global.bridge && typeof global.bridge.fromWeb === 'function') {
            global.bridge.fromWeb({ type: "clickcoordinates", lng: Number(lng).toFixed(6), lat: Number(lat).toFixed(6) });
          }
        });
      };
      S.map.addEventListener('click', S.mapClickHandler);
    },
    offclickgetcoord: function(jsonMsg){
      if (S.mapClickHandler) { S.map.removeEventListener('click', S.mapClickHandler); S.mapClickHandler = null; }
      S.isCoordPickMode = false;
      S.map.setDefaultCursor && S.map.setDefaultCursor('');
      U.setMarkersVisible(true);
      S.map.enableInertialDragging();
      S.map.enableContinuousZoom();
    },
    enableDrag: function(){ S.map.enableDragging(); },
    disableDrag: function(){ S.map.disableDragging(); },
    enableDoubleClickZoom: function(){ S.map.enableDoubleClickZoom(); },
    disableDoubleClickZoom: function(){ S.map.disableDoubleClickZoom(); },
    enableScrollWheelZoom: function(){ S.map.enableScrollWheelZoom(); },
    disableScrollWheelZoom: function(){ S.map.disableScrollWheelZoom(); },
    enableInertia: function(){ S.map.enableInertialDragging(); },
    disableInertia: function(){ S.map.disableInertialDragging(); },
    enableKeyboard: function(){ S.map.enableKeyboard(); },
    disableKeyboard: function(){ S.map.disableKeyboard(); },
    enablescale: function(){ if (!S.scaleCtrl) { S.scaleCtrl = new BMapGL.ScaleControl(); S.map.addControl(S.scaleCtrl); } },
    disablescale: function(){ if (S.scaleCtrl) { S.map.removeControl(S.scaleCtrl); S.scaleCtrl = null; } },
    enablecontextmenu: function(){ S.map.addContextMenu(menu); },
    disablecontextmenu: function(){},
    enableContinuousZoom: function(){ S.map.enableContinuousZoom(); },
    disableContinuousZoom: function(){ S.map.disableContinuousZoom(); },
    enableglayer: function(){ S.map.enableDragging(); },
    disableglayer: function(){ S.map.disableDragging(); },
    removepoint: function(jsonMsg){
      let removed = false, removedId = null, removedLng = null, removedLat = null;
      const rawId = (jsonMsg && typeof jsonMsg.id !== 'undefined') ? jsonMsg.id : null;
      const idNum = Number(rawId);
      const idStr = (rawId === null || typeof rawId === 'undefined') ? '' : String(rawId).trim();
      const tryKeys = [];
      if (Number.isFinite(idNum)) tryKeys.push(idNum);
      if (idStr !== '') tryKeys.push(idStr);
      for (let i = 0; i < tryKeys.length; i++) {
        const key = tryKeys[i];
        if (S.markerMap.has(key)) {
          const rec = S.markerMap.get(key);
          if (rec && rec.marker) { S.map.removeOverlay(rec.marker); }
          S.markerMap.delete(key);
          removed = true; removedId = key; removedLng = rec.lng; removedLat = rec.lat;
          break;
        }
      }
      if (global.bridge && typeof global.bridge.fromWeb === 'function') {
        global.bridge.fromWeb({ type: "removepoint_ack", id: removedId, lng: removedLng, lat: removedLat, removed });
      }
    },
    removerect: function(jsonMsg){
      let removed = false, removedId = null, removedSwlng = null, removedSwlat = null, removedNelng = null, removedNelat = null;
      const rawId = (jsonMsg && typeof jsonMsg.id !== 'undefined') ? jsonMsg.id : null;
      const idNum = Number(rawId);
      const idStr = (rawId === null || typeof rawId === 'undefined') ? '' : String(rawId).trim();
      const tryKeys = [];
      if (Number.isFinite(idNum)) tryKeys.push(idNum);
      if (idStr !== '') tryKeys.push(idStr);
      for (let i = 0; i < tryKeys.length; i++) {
        const key = tryKeys[i];
        if (S.polygonMap.has(key)) {
          const poly = S.polygonMap.get(key);
          const info = S.polygonInfoMap.get(key);
          if (poly) { S.map.removeOverlay(poly); }
          S.polygonMap.delete(key);
          S.polygonInfoMap.delete(key);
          removed = true; removedId = key;
          if (info) { removedSwlng = info.swlng; removedSwlat = info.swlat; removedNelng = info.nelng; removedNelat = info.nelat; }
          break;
        }
      }
      if (global.bridge && typeof global.bridge.fromWeb === 'function') {
        global.bridge.fromWeb({ type: "removerect_ack", id: removedId, swlng: removedSwlng, swlat: removedSwlat, nelng: removedNelng, nelat: removedNelat, removed });
      }
    },
    init_counters: function(jsonMsg){
      if (typeof jsonMsg.polygonStartId === 'number' && jsonMsg.polygonStartId >= 1) { S.polygonIdCounter = jsonMsg.polygonStartId; } else { S.polygonIdCounter = 1; }
      if (typeof jsonMsg.markerStartId === 'number' && jsonMsg.markerStartId >= 1) { S.markerIdCounter = jsonMsg.markerStartId; } else { S.markerIdCounter = 1; }
      if (global.bridge && typeof global.bridge.fromWeb === 'function') {
        global.bridge.fromWeb({ type: "init_counters_ack", polygonIdCounter: S.polygonIdCounter, markerIdCounter: S.markerIdCounter });
      }
    },
    history: function(jsonMsg){
      const mode = (jsonMsg.mode === 'overwrite') ? 'overwrite' : 'skip';
      const points = Array.isArray(jsonMsg.points) ? jsonMsg.points : [];
      const rects = Array.isArray(jsonMsg.rects) ? jsonMsg.rects : [];
      let addedP = 0, addedR = 0, skipped = 0;
      points.forEach(p => {
        const key = Number.isFinite(Number(p.id)) ? Number(p.id) : p.id;
        const existed = S.markerMap.has(key);
        if (mode === 'skip' && existed) { skipped++; return; }
        if (mode === 'overwrite' && existed) { const old = S.markerMap.get(key); if (old && old.marker) { S.map.removeOverlay(old.marker); } S.markerMap.delete(key); }
        O.addOrUpdateMarker(key, p.lng, p.lat, p.remark || "", mode) && addedP++;
      });
      rects.forEach(r => {
        const key = Number.isFinite(Number(r.id)) ? Number(r.id) : r.id;
        const existed = S.polygonMap.has(key);
        if (mode === 'skip' && existed) { skipped++; return; }
        if (mode === 'overwrite' && existed) { const old = S.polygonMap.get(key); if (old) { S.map.removeOverlay(old); } S.polygonMap.delete(key); S.polygonInfoMap.delete(key); }
        O.addOrUpdatePolygon(key, r.swlng, r.swlat, r.nelng, r.nelat, r.remark || "", mode) && addedR++;
      });
      if (global.bridge && typeof global.bridge.fromWeb === 'function') {
        global.bridge.fromWeb({ type: "history_ack", addedPoints: addedP, addedRects: addedR, skipped });
      }
    },
    enableDistanceTool: function(){ T.enableDistanceTool(); },
    disableDistanceTool: function(){ T.disableDistanceTool(); },
    clearAll: function(jsonMsg){
      let removedPoints = 0, removedRects = 0;
      
      // 清理所有标点
      S.markerMap.forEach((rec, key) => {
        if (rec && rec.marker) {
          S.map.removeOverlay(rec.marker);
          removedPoints++;
        }
      });
      S.markerMap.clear();
      
      // 清理所有矩形
      S.polygonMap.forEach((polygon, key) => {
        if (polygon) {
          S.map.removeOverlay(polygon);
          removedRects++;
        }
      });
      S.polygonMap.clear();
      S.polygonInfoMap.clear();
      
      // 隐藏共享信息窗口
      try { U.hideSharedInfo(); } catch(_) {}
      
      // 发送确认消息
      if (global.bridge && typeof global.bridge.fromWeb === 'function') {
        global.bridge.fromWeb({ 
          type: "clearAll_ack", 
          removedPoints, 
          removedRects 
        });
      }
    }
  };

  function handleMessage(jsonMsg){
    const handler = messageHandlers[jsonMsg.type];
    if (handler) { handler(jsonMsg); } else { console.warn('未知消息类型:', jsonMsg.type); }
  }

  global.BDMAP.handlers = { messageHandlers, handleMessage };
})(window);


