(function(global){
  const S = global.BDMAP.state;

  function enableDistanceTool(){
    if (!S.distanceTool) {
      S.distanceTool = new BMapGL.DistanceTool(S.map);
    }
    S.distanceTool.open();
  }

  function disableDistanceTool(){
    if (S.distanceTool) {
      S.distanceTool.close();
    }
  }

  global.BDMAP.tools = { enableDistanceTool, disableDistanceTool };
})(window);


