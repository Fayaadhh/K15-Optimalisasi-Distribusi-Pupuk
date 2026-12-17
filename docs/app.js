/* K15 - Demo web statis. Logika mencerminkan implementasi C++17.
 * Simulasi UAS, data sintetis/fiktif. BUKAN rekomendasi pemupukan nyata.
 * Tanpa library eksternal, tanpa backend.
 */
(function () {
  'use strict';

  // ====== DATASET CSV ASLI (30 record, seed 42) ======
  var CSV_RAW = [
    "id,nama_lokasi,kebutuhan_pupuk_kg,luas_lahan_ha,tahap_pertumbuhan,stok_pupuk_kg,jarak_km,urgensi_level,status,data_origin,seed",
    "K15-001,Desa Fiktif Lembah 01,327.45,1.26,vegetatif,129.51,1.49,3,VALID,SYNTHETIC,42",
    "K15-002,Desa Fiktif Bukit 02,295.98,1.79,awal,254.54,0.00,0,VALID,SYNTHETIC,42",
    "K15-003,Desa Fiktif Sawah 03,431.09,2.02,generatif,232.53,9.10,2,VALID,SYNTHETIC,42",
    "K15-004,Desa Fiktif Ladang 04,79.85,1.80,pascapanen,111.65,0.62,0,VALID,SYNTHETIC,42",
    "K15-005,Desa Fiktif Rawa 05,554.65,2.92,awal,393.54,0.00,1,VALID,SYNTHETIC,42",
    "K15-006,Desa Fiktif Dataran 06,78.75,1.86,pascapanen,50.76,3.36,1,VALID,SYNTHETIC,42",
    "K15-007,Desa Fiktif Pesisir 07,609.71,11.49,pascapanen,677.30,8.18,0,VALID,SYNTHETIC,42",
    "K15-008,Desa Fiktif Umbul 08,199.84,0.66,vegetatif,215.02,5.92,1,VALID,SYNTHETIC,42",
    "K15-009,Desa Fiktif Teras 09,568.82,2.32,generatif,498.61,12.28,0,VALID,SYNTHETIC,42",
    "K15-010,Desa Fiktif Embung 10,1050.64,5.99,awal,550.75,23.90,3,VALID,SYNTHETIC,42",
    "K15-011,Desa Fiktif Lembah 11,180.06,0.58,vegetatif,121.20,20.17,1,VALID,SYNTHETIC,42",
    "K15-012,Desa Fiktif Bukit 12,7645.26,26.16,vegetatif,6689.52,19.55,0,VALID,SYNTHETIC,42",
    "K15-013,Desa Fiktif Sawah 13,6599.49,26.07,generatif,3328.00,20.51,2,VALID,SYNTHETIC,42",
    "K15-014,Desa Fiktif Ladang 14,565.88,1.78,vegetatif,359.51,0.00,2,VALID,SYNTHETIC,42",
    "K15-015,Desa Fiktif Rawa 15,129.89,0.80,awal,181.85,10.54,0,VALID,SYNTHETIC,42",
    "K15-016,Desa Fiktif Dataran 16,149.38,0.59,generatif,121.16,7.76,1,VALID,SYNTHETIC,42",
    "K15-017,Desa Fiktif Pesisir 17,998.17,3.36,vegetatif,736.50,19.16,2,VALID,SYNTHETIC,42",
    "K15-018,Desa Fiktif Umbul 18,524.90,2.08,generatif,178.97,15.26,2,VALID,SYNTHETIC,42",
    "K15-019,Desa Fiktif Teras 19,634.71,3.63,awal,498.17,0.00,0,VALID,SYNTHETIC,42",
    "K15-020,Desa Fiktif Embung 20,1488.01,5.71,generatif,853.80,11.97,2,VALID,SYNTHETIC,42",
    "K15-021,Desa Fiktif Lembah 21,398.01,1.35,vegetatif,330.19,0.00,1,VALID,SYNTHETIC,42",
    "K15-022,Desa Fiktif Bukit 22,219.46,1.37,awal,265.00,10.30,1,VALID,SYNTHETIC,42",
    "K15-023,Desa Fiktif Sawah 23,9403.53,27.74,vegetatif,8017.22,39.57,0,VALID,SYNTHETIC,42",
    "K15-024,Desa Fiktif Ladang 24,1445.45,4.66,vegetatif,722.69,14.59,2,VALID,SYNTHETIC,42",
    "K15-025,Desa Fiktif Rawa 25,405.49,7.55,pascapanen,269.29,5.41,0,VALID,SYNTHETIC,42",
    "K15-026,Desa Fiktif Dataran 26,7494.99,22.62,generatif,3644.01,15.05,2,VALID,SYNTHETIC,42",
    "K15-027,Desa Fiktif Pesisir 27,1317.66,7.04,awal,494.37,10.44,3,VALID,SYNTHETIC,42",
    "K15-028,Desa Fiktif Umbul 28,1217.69,27.06,pascapanen,0.00,29.95,4,VALID,SYNTHETIC,42",
    "K15-029,Desa Fiktif Teras 29,618.50,2.63,generatif,804.05,2.51,0,VALID,SYNTHETIC,42",
    "K15-030,Desa Fiktif Embung 30,7872.13,24.82,vegetatif,6965.74,0.00,0,VALID,SYNTHETIC,42"
  ].join("\n");

  // ====== UTIL ======
  function toLowerAscii(s){ return String(s == null ? '' : s).toLowerCase(); }
  function trim(s){ return String(s == null ? '' : s).replace(/^\s+|\s+$/g,''); }
  function isMissingToken(s){
    var t = toLowerAscii(trim(s));
    return t === '' || t === 'tidak diketahui' || t === 'tidak_diketahui' || t === 'unknown' || t === 'null' || t === '-' || t === 'n/a' || t === 'na';
  }
  function isValidStage(s){
    var t = toLowerAscii(trim(s));
    return t==='awal'||t==='vegetatif'||t==='generatif'||t==='pascapanen';
  }
  function isFiniteNum(x){ return typeof x === 'number' && isFinite(x) && !isNaN(x); }
  function clamp01(v){ if(v<0) return 0; if(v>1) return 1; return v; }
  function fmt2(x){ return (isFiniteNum(x)) ? x.toFixed(2) : '-'; }
  function fmtNum(x){ return (isFiniteNum(x)) ? (Math.round(x*100)/100).toFixed(2) : '?'; }
  function esc(s){ return String(s).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;').replace(/"/g,'&quot;'); }

  // ====== PARSE CSV (manual, simple - dataset has no quoted commas) ======
  function parseCsv(text){
    var lines = text.replace(/\r\n/g,'\n').replace(/\r/g,'\n').split('\n');
    var out = [];
    if(lines.length === 0) return out;
    var header = splitCsvLine(lines[0]);
    for(var i=1;i<lines.length;i++){
      var line = lines[i];
      if(trim(line) === '') continue;
      var cols = splitCsvLine(line);
      var obj = {};
      for(var j=0;j<header.length;j++){
        obj[trim(header[j])] = (j < cols.length) ? cols[j] : '';
      }
      out.push(obj);
    }
    return out;
  }
  function splitCsvLine(line){
    // supports quoted fields (basic)
    var fields=[], cur='', inQ=false;
    for(var i=0;i<line.length;i++){
      var ch=line[i];
      if(inQ){
        if(ch==='"'){ if(i+1<line.length && line[i+1]==='"'){ cur+='"'; i++; } else { inQ=false; } }
        else cur+=ch;
      } else {
        if(ch==='"') inQ=true;
        else if(ch===','){ fields.push(cur); cur=''; }
        else cur+=ch;
      }
    }
    fields.push(cur);
    return fields;
  }

  function toNumberOrNaN(raw){
    var t = trim(raw);
    if(isMissingToken(t)) return NaN;
    var n = Number(t);
    return (isFiniteNum(n)) ? n : NaN;
  }
  function toIntOrMissing(raw){
    var t = trim(raw);
    if(isMissingToken(t)) return null; // missing sentinel
    if(!/^-?\d+$/.test(t)) return NaN; // invalid int token
    var n = parseInt(t,10);
    return isNaN(n) ? NaN : n;
  }

  function makeCandidate(obj){
    var c = {
      id: trim(obj.id || ''),
      nama_lokasi: trim(obj.nama_lokasi || ''),
      kebutuhan_pupuk_kg: toNumberOrNaN(obj.kebutuhan_pupuk_kg),
      luas_lahan_ha: toNumberOrNaN(obj.luas_lahan_ha),
      tahap_pertumbuhan: trim(obj.tahap_pertumbuhan || ''),
      stok_pupuk_kg: toNumberOrNaN(obj.stok_pupuk_kg),
      jarak_km: toNumberOrNaN(obj.jarak_km),
      urgensi_level: toIntOrMissing(obj.urgensi_level),
      status: '',
      alasan_status: '',
      // derived
      defisit_kg: 0, rasio_stok: 0,
      skor_kebutuhan: 0, skor_luas: 0, skor_tahap: 0,
      skor_rasio: 0, skor_jarak: 0, skor_urgensi: 0,
      m1: 0, m2: 0, skor_akhir: 0
    };
    evaluateStatus(c);
    return c;
  }

  function cloneCandidate(c){
    return JSON.parse(JSON.stringify(c));
  }

  // ====== VALIDASI STATUS (cermin candidate.cpp) ======
  function evaluateStatus(c){
    var missing = [];
    var invalid = [];
    if(isMissingToken(c.id)) missing.push('id');
    if(isMissingToken(c.nama_lokasi)) missing.push('nama_lokasi');
    if(!isFiniteNum(c.kebutuhan_pupuk_kg)) missing.push('kebutuhan_pupuk_kg');
    if(!isFiniteNum(c.luas_lahan_ha)) missing.push('luas_lahan_ha');
    if(isMissingToken(c.tahap_pertumbuhan)) missing.push('tahap_pertumbuhan');
    if(!isFiniteNum(c.stok_pupuk_kg)) missing.push('stok_pupuk_kg');
    if(!isFiniteNum(c.jarak_km)) missing.push('jarak_km');
    if(c.urgensi_level === null || c.urgensi_level === undefined) missing.push('urgensi_level');
    // urgensi_level NaN means bad token -> invalid (not missing). handle below.

    if(missing.length > 0){
      c.status = 'DATA_INCOMPLETE';
      c.alasan_status = 'kosong/tidak diketahui: ' + missing.join(', ');
      return;
    }

    if(typeof c.urgensi_level === 'number' && isNaN(c.urgensi_level)) invalid.push('urgensi_level bukan bilangan bulat');
    if(isFiniteNum(c.kebutuhan_pupuk_kg) && c.kebutuhan_pupuk_kg <= 0) invalid.push('kebutuhan_pupuk_kg<=0');
    if(isFiniteNum(c.luas_lahan_ha) && c.luas_lahan_ha <= 0) invalid.push('luas_lahan_ha<=0');
    if(isFiniteNum(c.stok_pupuk_kg) && c.stok_pupuk_kg < 0) invalid.push('stok_pupuk_kg<0');
    if(isFiniteNum(c.jarak_km) && c.jarak_km < 0) invalid.push('jarak_km<0');
    if(!isValidStage(c.tahap_pertumbuhan)) invalid.push('tahap_pertumbuhan tidak dikenal');
    if(!(typeof c.urgensi_level === 'number' && !isNaN(c.urgensi_level) && c.urgensi_level >= 0 && c.urgensi_level <= 4)) {
      // only add if not already added as NaN token
      if(!(typeof c.urgensi_level === 'number' && isNaN(c.urgensi_level))) invalid.push('urgensi_level di luar 0-4');
    }

    if(invalid.length > 0){
      c.status = 'INVALID';
      c.alasan_status = 'di luar rentang/domain: ' + invalid.join(', ');
      return;
    }
    c.status = 'VALID';
    c.alasan_status = '-';
  }

  // ====== SCORING (cermin m1.cpp, m2.cpp, final_score.cpp) ======
  function normalizeBenefit(value, min, max){
    if(max === min) return 50.0;
    return 100.0 * clamp01((value - min) / (max - min));
  }
  function normalizeCost(value, min, max){
    if(max === min) return 50.0;
    return 100.0 * clamp01((max - value) / (max - min));
  }
  function stageCategoryScore(stage){
    var t = toLowerAscii(stage);
    if(t==='awal') return 60.0;
    if(t==='vegetatif') return 100.0;
    if(t==='generatif') return 80.0;
    if(t==='pascapanen') return 0.0;
    return null; // unknown
  }
  function urgencyOrdinalScore(level){
    if(typeof level !== 'number' || isNaN(level) || level < 0 || level > 4) return null;
    return level * 25.0;
  }
  function aggregateM1(skKebutuhan, skLuas, skTahap){ return 0.50*skKebutuhan + 0.30*skLuas + 0.20*skTahap; }
  function aggregateM2(skRasio, skJarak, skUrgensi){ return 0.50*skRasio + 0.30*skJarak + 0.20*skUrgensi; }
  function combineFinalScore(m1,m2){ return 0.50*m1 + 0.50*m2; }

  function computeM1(records){
    var summary = {total:records.length, valid:0, excluded:0, min_defisit:0,max_defisit:0,min_luas:0,max_luas:0, defisit_flat:false, luas_flat:false};
    var validIdx = [];
    // reset M1 fields
    for(var i=0;i<records.length;i++){
      var c = records[i];
      c.skor_kebutuhan=0; c.skor_luas=0; c.skor_tahap=0; c.m1=0; c.defisit_kg=0;
      evaluateStatus(c);
      if(c.status !== 'VALID') continue;
      var stg = stageCategoryScore(c.tahap_pertumbuhan);
      if(stg === null){
        c.status='INVALID'; c.alasan_status='tahap_pertumbuhan tidak dikenal: '+c.tahap_pertumbuhan; continue;
      }
      var deficit = c.kebutuhan_pupuk_kg - c.stok_pupuk_kg;
      if(deficit < 0) deficit = 0;
      c.defisit_kg = deficit;
      validIdx.push(i);
    }
    summary.valid = validIdx.length;
    summary.excluded = summary.total - summary.valid;
    if(validIdx.length === 0) return summary;
    var first = records[validIdx[0]];
    summary.min_defisit=first.defisit_kg; summary.max_defisit=first.defisit_kg;
    summary.min_luas=first.luas_lahan_ha; summary.max_luas=first.luas_lahan_ha;
    for(var k=1;k<validIdx.length;k++){
      var cc = records[validIdx[k]];
      if(cc.defisit_kg < summary.min_defisit) summary.min_defisit = cc.defisit_kg;
      if(cc.defisit_kg > summary.max_defisit) summary.max_defisit = cc.defisit_kg;
      if(cc.luas_lahan_ha < summary.min_luas) summary.min_luas = cc.luas_lahan_ha;
      if(cc.luas_lahan_ha > summary.max_luas) summary.max_luas = cc.luas_lahan_ha;
    }
    summary.defisit_flat = (summary.max_defisit === summary.min_defisit);
    summary.luas_flat = (summary.max_luas === summary.min_luas);
    for(var m=0;m<validIdx.length;m++){
      var r = records[validIdx[m]];
      r.skor_kebutuhan = normalizeBenefit(r.defisit_kg, summary.min_defisit, summary.max_defisit);
      r.skor_luas = normalizeBenefit(r.luas_lahan_ha, summary.min_luas, summary.max_luas);
      r.skor_tahap = stageCategoryScore(r.tahap_pertumbuhan);
      r.m1 = aggregateM1(r.skor_kebutuhan, r.skor_luas, r.skor_tahap);
    }
    return summary;
  }

  function computeM2(records){
    var summary = {total:records.length, valid:0, excluded:0, min_rasio:0,max_rasio:0,min_jarak:0,max_jarak:0, rasio_flat:false, jarak_flat:false};
    var validIdx = [];
    for(var i=0;i<records.length;i++){
      var c = records[i];
      c.skor_rasio=0; c.skor_jarak=0; c.skor_urgensi=0; c.m2=0; c.rasio_stok=0;
      evaluateStatus(c);
      if(c.status !== 'VALID') continue;
      if(c.kebutuhan_pupuk_kg <= 0){
        c.status='INVALID'; c.alasan_status='kebutuhan_pupuk_kg<=0 (pembagian nol rasio stok)'; continue;
      }
      c.rasio_stok = c.stok_pupuk_kg / c.kebutuhan_pupuk_kg;
      var urg = urgencyOrdinalScore(c.urgensi_level);
      if(urg === null){ c.status='INVALID'; c.alasan_status='urgensi_level di luar 0-4'; continue; }
      validIdx.push(i);
    }
    summary.valid = validIdx.length;
    summary.excluded = summary.total - summary.valid;
    if(validIdx.length === 0) return summary;
    var first = records[validIdx[0]];
    summary.min_rasio=first.rasio_stok; summary.max_rasio=first.rasio_stok;
    summary.min_jarak=first.jarak_km; summary.max_jarak=first.jarak_km;
    for(var k=1;k<validIdx.length;k++){
      var cc=records[validIdx[k]];
      if(cc.rasio_stok < summary.min_rasio) summary.min_rasio = cc.rasio_stok;
      if(cc.rasio_stok > summary.max_rasio) summary.max_rasio = cc.rasio_stok;
      if(cc.jarak_km < summary.min_jarak) summary.min_jarak = cc.jarak_km;
      if(cc.jarak_km > summary.max_jarak) summary.max_jarak = cc.jarak_km;
    }
    summary.rasio_flat = (summary.max_rasio === summary.min_rasio);
    summary.jarak_flat = (summary.max_jarak === summary.min_jarak);
    for(var m=0;m<validIdx.length;m++){
      var r = records[validIdx[m]];
      r.skor_rasio = normalizeCost(r.rasio_stok, summary.min_rasio, summary.max_rasio);
      r.skor_jarak = normalizeCost(r.jarak_km, summary.min_jarak, summary.max_jarak);
      r.skor_urgensi = urgencyOrdinalScore(r.urgensi_level);
      r.m2 = aggregateM2(r.skor_rasio, r.skor_jarak, r.skor_urgensi);
    }
    return summary;
  }

  function computeFinalScores(records){
    // works on given array (clones logic of C++: evaluate then compute on same vector)
    var all = records.map(cloneCandidate);
    // recompute M1 and M2 on the same array (C++ calls computeM1 then computeM2 which re-evaluate)
    computeM1(all);
    computeM2(all);
    // compute final for VALID
    var ranked = [];
    var excluded = [];
    for(var i=0;i<all.length;i++){
      var c = all[i];
      // C++: computeM1/computeM2 both evaluateStatus; final status is result after both passes.
      // Need to mirror: M2 ran after M1 and re-evaluated status + computed M2; M1 fields remain but
      // status may have been changed by M2? In C++: computeM1 sets status/evaluates, computes m1 for validIdx.
      // then computeM2 evaluates again and may invalidate; but computeM2 does NOT recompute m1. computeFinal does:
      // computeM1(records); computeM2(records); then sets skor_akhir for status==VALID.
      // So a record invalidated by M2 would have status INVALID but m1 value from M1 pass may remain. We'll mirror that.
      // Our computeM1/computeM2 above reset their own fields and re-evaluate; so calling in sequence means M2's
      // evaluateStatus runs last for each record (and may set INVALID for rasio/urgensi). That matches.
      // But M1 fields computed earlier remain on record. Yes.
      // However because we reset M1 fields at start of computeM1 and M2 fields at start of computeM2, order is fine.
      // One subtlety: computeM2 re-evaluates status and may mark INVALID for rasio divide-by-zero; M1 already computed m1
      // for it in M1 pass? In C++ computeM1: evaluates, if becomes INVALID due to stage it skips; else it computes m1.
      // computeM2: evaluates again from scratch (evaluateStatus resets based on fields), then may mark INVALID for ratio.
      // So a record could be VALID for M1 but INVALID for M2 (e.g. kebutuhan <=0 already caught) - but kebutuhan<=0
      // is caught by evaluateStatus so both would catch. Another case: none in dataset.
      // We'll follow C++ actual sequence by recomputing on same objects:
      if(c.status === 'VALID') {
        c.skor_akhir = combineFinalScore(c.m1, c.m2);
        ranked.push(c);
      } else {
        c.skor_akhir = 0; // not used
        excluded.push(c);
      }
    }
    // sort ranked
    selectionSortByRanking(ranked);
    return { all: all, ranked: ranked, excluded: excluded, total: all.length, valid: ranked.length, excludedCount: excluded.length };
  }

  // ====== SORTING (cermin sorting.cpp) ======
  function isBetterForRanking(a,b){
    if(a.skor_akhir !== b.skor_akhir) return a.skor_akhir > b.skor_akhir;
    if(a.m1 !== b.m1) return a.m1 > b.m1;
    if(a.defisit_kg !== b.defisit_kg) return a.defisit_kg > b.defisit_kg;
    return a.id < b.id;
  }
  function selectionSortByRanking(arr){
    for(var i=0;i<arr.length-1;i++){
      var best=i;
      for(var j=i+1;j<arr.length;j++){
        if(isBetterForRanking(arr[j], arr[best])) best=j;
      }
      if(best!==i){ var tmp=arr[i]; arr[i]=arr[best]; arr[best]=tmp; }
    }
    return arr;
  }
  function selectionSortByDeficit(arr){
    for(var i=0;i<arr.length-1;i++){
      var best=i;
      for(var j=i+1;j<arr.length;j++){
        if(arr[j].defisit_kg > arr[best].defisit_kg ||
          (arr[j].defisit_kg === arr[best].defisit_kg && arr[j].id < arr[best].id)) best=j;
      }
      if(best!==i){ var tmp=arr[i]; arr[i]=arr[best]; arr[best]=tmp; }
    }
    return arr;
  }
  function selectionSortById(arr){
    for(var i=0;i<arr.length-1;i++){
      var best=i;
      for(var j=i+1;j<arr.length;j++){ if(arr[j].id < arr[best].id) best=j; }
      if(best!==i){ var tmp=arr[i]; arr[i]=arr[best]; arr[best]=tmp; }
    }
    return arr;
  }
  function selectionSortByJarak(arr){
    for(var i=0;i<arr.length-1;i++){
      var best=i;
      for(var j=i+1;j<arr.length;j++){
        var aj = isFiniteNum(arr[j].jarak_km)?arr[j].jarak_km:Infinity;
        var ab = isFiniteNum(arr[best].jarak_km)?arr[best].jarak_km:Infinity;
        if(aj < ab || (aj===ab && arr[j].id < arr[best].id)) best=j;
      }
      if(best!==i){ var tmp=arr[i]; arr[i]=arr[best]; arr[best]=tmp; }
    }
    return arr;
  }

  // ====== SEARCH (cermin searching.cpp) ======
  function linearSearchById(list, id){
    for(var i=0;i<list.length;i++){ if(list[i].id === id) return i; } // index
    return -1;
  }
  function linearSearchByNameContains(list, needle){
    var out = [];
    if(isMissingToken(needle)) return out;
    var needleLower = toLowerAscii(trim(needle));
    for(var i=0;i<list.length;i++){
      var nameLower = toLowerAscii(list[i].nama_lokasi || '');
      if(needleLower.length <= nameLower.length){
        var found = false;
        // manual substring scan like C++
        for(var p=0; p + needleLower.length <= nameLower.length; p++){
          var match = true;
          for(var q=0;q<needleLower.length;q++){
            if(nameLower[p+q] !== needleLower[q]){ match=false; break; }
          }
          if(match){ found=true; break; }
        }
        if(found) out.push(i);
      }
    }
    return out;
  }

  // ====== STATE ======
  var records = [];
  var view = { mode:'all', indices:null, sortKey:'none', label:'Semua record' };
  var lastSummary = null;
  var editingId = null;
  var stack = []; // LIFO, top at end
  var STACK_CAP = 64;

  function pushAction(action){
    if(stack.length >= STACK_CAP){ showMsg('Stack penuh (64). Aksi tidak dicatat.', 'warn'); return false; }
    stack.push(action);
    renderStack();
    return true;
  }
  function popAction(){
    if(stack.length === 0) return null;
    var a = stack.pop();
    renderStack();
    return a;
  }

  // ====== INIT ======
  function loadDefaultDataset(){
    var rows = parseCsv(CSV_RAW);
    records = rows.map(makeCandidate);
    // dedupe by ID keep first (like loader)
    var seen = {};
    var uniq = [];
    for(var i=0;i<records.length;i++){
      var id = records[i].id;
      if(seen[id]) continue;
      seen[id]=true; uniq.push(records[i]);
    }
    records = uniq;
    stack = [];
    editingId = null;
    view = {mode:'all', indices:null, sortKey:'none', label:'Semua record'};
    lastSummary = null;
    renderStack();
    renderAll();
    showMsg('Dataset sintetis dimuat: ' + records.length + ' record (seed 42).', 'ok');
  }

  function getDisplayList(){
    var list = [];
    if(view.mode === 'all' || !view.indices){
      for(var i=0;i<records.length;i++) list.push({idx:i, rec:records[i]});
    } else {
      for(var k=0;k<view.indices.length;k++){
        var ix = view.indices[k];
        if(ix>=0 && ix<records.length) list.push({idx:ix, rec:records[ix]});
      }
    }
    return list;
  }

  function ensureComputed(){
    // compute on a clone for scoring display but we need to store scores on actual records for table/ranking
    // We'll compute in place mirroring C++ by copying results back.
    var summary = computeFinalScores(records);
    // map back computed values to original records by ID
    var byId = {};
    for(var i=0;i<summary.all.length;i++){ byId[summary.all[i].id] = summary.all[i]; }
    for(var j=0;j<records.length;j++){
      var c = byId[records[j].id];
      if(c){
        records[j].defisit_kg=c.defisit_kg; records[j].rasio_stok=c.rasio_stok;
        records[j].skor_kebutuhan=c.skor_kebutuhan; records[j].skor_luas=c.skor_luas; records[j].skor_tahap=c.skor_tahap;
        records[j].skor_rasio=c.skor_rasio; records[j].skor_jarak=c.skor_jarak; records[j].skor_urgensi=c.skor_urgensi;
        records[j].m1=c.m1; records[j].m2=c.m2; records[j].skor_akhir=c.skor_akhir;
        records[j].status=c.status; records[j].alasan_status=c.alasan_status;
      } else {
        evaluateStatus(records[j]);
      }
    }
    lastSummary = summary;
    return summary;
  }

  // ====== RENDER ======
  function renderAll(){
    // recompute scores for current records so table shows M1/M2/S
    var summary = ensureComputed();
    renderStats(summary);
    renderTable();
    renderRanking(summary);
    renderExcluded(summary);
  }

  function renderStats(summary){
    var total = records.length;
    var valid = 0; for(var i=0;i<records.length;i++) if(records[i].status==='VALID') valid++;
    var exc = total - valid;
    document.getElementById('statTotal').textContent = total;
    document.getElementById('statValid').textContent = valid;
    document.getElementById('statExcluded').textContent = exc;
    var top = '-';
    if(summary && summary.ranked && summary.ranked.length>0) top = summary.ranked[0].id;
    document.getElementById('statTop').textContent = top;
  }

  function renderTable(){
    var tbody = document.getElementById('tableBody');
    var list = getDisplayList();
    document.getElementById('tableCount').textContent = list.length + ' baris' + (view.mode!=='all' ? ' ('+view.label+')' : '');
    if(list.length === 0){
      tbody.innerHTML = '<tr><td colspan="16" class="muted">Tidak ada data untuk filter ini.</td></tr>';
      return;
    }
    var html = '';
    for(var i=0;i<list.length;i++){
      var r = list[i].rec;
      var idx = list[i].idx;
      var stClass = r.status==='VALID' ? 'st-valid' : (r.status==='DATA_INCOMPLETE' ? 'st-incomplete' : 'st-invalid');
      var rowClass = (r.status!=='VALID' ? 'row-excluded' : '') + (editingId === r.id ? ' row-editing' : '');
      html += '<tr class="'+rowClass+'">';
      html += '<td class="num">'+(i+1)+'</td>';
      html += '<td class="nowrap">'+esc(r.id)+'</td>';
      html += '<td>'+esc(r.nama_lokasi)+'</td>';
      html += '<td class="num">'+fmtNum(r.kebutuhan_pupuk_kg)+'</td>';
      html += '<td class="num">'+fmtNum(r.luas_lahan_ha)+'</td>';
      html += '<td>'+esc(r.tahap_pertumbuhan)+'</td>';
      html += '<td class="num">'+fmtNum(r.stok_pupuk_kg)+'</td>';
      html += '<td class="num">'+fmtNum(r.jarak_km)+'</td>';
      html += '<td class="num">'+(r.urgensi_level===null||r.urgensi_level===undefined?'?':esc(String(r.urgensi_level)))+'</td>';
      html += '<td class="num">'+(isFiniteNum(r.defisit_kg)?fmt2(r.defisit_kg):'-')+'</td>';
      html += '<td class="num">'+(isFiniteNum(r.rasio_stok)?fmt2(r.rasio_stok):'-')+'</td>';
      html += '<td class="num">'+(r.status==='VALID'?fmt2(r.m1):'-')+'</td>';
      html += '<td class="num">'+(r.status==='VALID'?fmt2(r.m2):'-')+'</td>';
      html += '<td class="num"><strong>'+(r.status==='VALID'?fmt2(r.skor_akhir):'-')+'</strong></td>';
      html += '<td><span class="status-pill '+stClass+'" title="'+esc(r.alasan_status||'')+'">'+esc(r.status||'?')+'</span></td>';
      html += '<td class="action-cell">';
      html += '<button class="btn btn-secondary btn-sm" data-act="edit" data-id="'+esc(r.id)+'">Edit</button>';
      html += '<button class="btn btn-danger btn-sm" data-act="del" data-id="'+esc(r.id)+'">Hapus</button>';
      html += '</td>';
      html += '</tr>';
    }
    tbody.innerHTML = html;
  }

  function renderRanking(summary){
    var tbody = document.getElementById('rankBody');
    if(!summary || !summary.ranked) { tbody.innerHTML = '<tr><td colspan="6" class="muted">Belum ada perhitungan.</td></tr>'; return; }
    if(summary.ranked.length === 0){ tbody.innerHTML = '<tr><td colspan="6" class="muted">Tidak ada record VALID untuk diranking.</td></tr>'; return; }
    var html='';
    for(var i=0;i<summary.ranked.length;i++){
      var c = summary.ranked[i];
      html += '<tr>';
      html += '<td class="num">'+(i+1)+'</td>';
      html += '<td class="nowrap">'+esc(c.id)+'</td>';
      html += '<td>'+esc(c.nama_lokasi)+'</td>';
      html += '<td class="num">'+fmt2(c.m1)+'</td>';
      html += '<td class="num">'+fmt2(c.m2)+'</td>';
      html += '<td class="num"><strong>'+fmt2(c.skor_akhir)+'</strong></td>';
      html += '</tr>';
    }
    tbody.innerHTML = html;
  }

  function renderExcluded(summary){
    var box = document.getElementById('excludedBox');
    if(!summary){ box.innerHTML = '<p class="muted">Belum ada perhitungan.</p>'; return; }
    if(!summary.excluded || summary.excluded.length === 0){
      box.innerHTML = '<div class="ok-note">Tidak ada record dikecualikan. Semua record VALID dan masuk ranking.</div>';
      return;
    }
    var html = '<div class="ok-note" style="margin-bottom:10px">Dikecualikan: <strong>'+summary.excluded.length+'</strong> record (tidak masuk ranking).</div>';
    for(var i=0;i<summary.excluded.length;i++){
      var c = summary.excluded[i];
      html += '<div class="excluded-item"><strong>'+esc(c.id)+'</strong> — '+esc(c.nama_lokasi)+'<br><span class="status-pill '+(c.status==='DATA_INCOMPLETE'?'st-incomplete':'st-invalid')+'">'+esc(c.status)+'</span> <span>'+esc(c.alasan_status)+'</span></div>';
    }
    box.innerHTML = html;
  }

  function renderStack(){
    var list = document.getElementById('stackList');
    document.getElementById('stackCount').textContent = stack.length + ' item';
    if(stack.length === 0){ list.innerHTML = '<li class="muted">Belum ada aksi.</li>'; return; }
    var html='';
    for(var i=stack.length-1;i>=0;i--){
      var a = stack[i];
      html += '<li><strong>'+esc(a.type)+'</strong> — '+esc(a.label) + (a.undoable?'':' <span class="muted">(non-undo)</span>') + '</li>';
    }
    list.innerHTML = html;
  }

  function showMsg(text, kind){
    var el = document.getElementById('formMsg');
    el.className = 'msg show ' + (kind||'ok');
    el.textContent = text;
  }
  function clearMsg(){ var el=document.getElementById('formMsg'); el.className='msg'; el.textContent=''; }

  // ====== FORM / CRUD ======
  function readForm(){
    var id = trim(document.getElementById('f_id').value);
    var nama = trim(document.getElementById('f_nama').value);
    var kebutuhan = toNumberOrNaN(document.getElementById('f_kebutuhan').value);
    var luas = toNumberOrNaN(document.getElementById('f_luas').value);
    var tahap = trim(document.getElementById('f_tahap').value);
    var stok = toNumberOrNaN(document.getElementById('f_stok').value);
    var jarak = toNumberOrNaN(document.getElementById('f_jarak').value);
    var urgRaw = trim(document.getElementById('f_urgensi').value);
    var urg = toIntOrMissing(urgRaw);
    // special: if select gave value but parse issue
    if(urg === null && urgRaw !== '') { var n=parseInt(urgRaw,10); urg = isNaN(n)?NaN:n; }
    var c = {
      id:id, nama_lokasi:nama, kebutuhan_pupuk_kg:kebutuhan, luas_lahan_ha:luas,
      tahap_pertumbuhan:tahap, stok_pupuk_kg:stok, jarak_km:jarak, urgensi_level:urg,
      status:'', alasan_status:'',
      defisit_kg:0, rasio_stok:0, skor_kebutuhan:0, skor_luas:0, skor_tahap:0,
      skor_rasio:0, skor_jarak:0, skor_urgensi:0, m1:0, m2:0, skor_akhir:0
    };
    evaluateStatus(c);
    return c;
  }
  function fillForm(c){
    document.getElementById('f_id').value = c.id || '';
    document.getElementById('f_nama').value = c.nama_lokasi || '';
    document.getElementById('f_kebutuhan').value = isFiniteNum(c.kebutuhan_pupuk_kg)? c.kebutuhan_pupuk_kg : '';
    document.getElementById('f_luas').value = isFiniteNum(c.luas_lahan_ha)? c.luas_lahan_ha : '';
    document.getElementById('f_tahap').value = isValidStage(c.tahap_pertumbuhan)? toLowerAscii(trim(c.tahap_pertumbuhan)) : 'awal';
    document.getElementById('f_stok').value = isFiniteNum(c.stok_pupuk_kg)? c.stok_pupuk_kg : '';
    document.getElementById('f_jarak').value = isFiniteNum(c.jarak_km)? c.jarak_km : '';
    document.getElementById('f_urgensi').value = (c.urgensi_level!==null && c.urgensi_level!==undefined && !isNaN(c.urgensi_level)) ? String(c.urgensi_level) : '0';
  }
  function clearForm(){
    document.getElementById('formRecord').reset();
    document.getElementById('f_tahap').value = 'awal';
    document.getElementById('f_urgensi').value = '0';
  }
  function setEditMode(id){
    editingId = id;
    var btn = document.getElementById('btnSimpan');
    var cancel = document.getElementById('btnBatalEdit');
    if(id){
      btn.textContent = 'Simpan Perubahan';
      cancel.style.display = 'inline-flex';
      document.getElementById('formHint').textContent = 'Mode edit: ID "'+id+'" akan diperbarui. Kosongkan field numerik tidak disarankan; gunakan nilai valid.';
    } else {
      btn.textContent = 'Tambah Record';
      cancel.style.display = 'none';
      document.getElementById('formHint').textContent = 'Field kosong/invalid akan ditandai DATA_INCOMPLETE/INVALID dan dikecualikan dari ranking.';
    }
  }

  function handleSubmit(e){
    e.preventDefault();
    clearMsg();
    var c = readForm();
    if(isMissingToken(c.id) || isMissingToken(c.nama_lokasi)){
      showMsg('ID dan nama lokasi wajib diisi.', 'err'); return;
    }
    // validate numeric parse for required numeric fields entered as bad text
    // readForm already gives NaN for bad token; but missing gives NaN for number fields -> becomes DATA_INCOMPLETE via evaluateStatus (which is allowed)
    // detect bad-number inputs (non-empty but NaN): check raw
    var bad = badNumericFields();
    if(bad.length>0){ showMsg('Input numerik tidak sah: '+bad.join(', ')+'. Perbaiki sebelum simpan.', 'err'); return; }

    if(editingId){
      var idx = linearSearchById(records, editingId);
      if(idx < 0){ showMsg('Record untuk diedit tidak ditemukan: '+editingId, 'err'); setEditMode(null); return; }
      // duplicate check if id changed
      if(c.id !== editingId && linearSearchById(records, c.id) !== -1){
        showMsg('ID duplikat: '+c.id+'. Perubahan dibatalkan.', 'err'); return;
      }
      var before = cloneCandidate(records[idx]);
      records[idx] = c;
      evaluateStatus(records[idx]);
      pushAction({type:'UPDATE', label:'UPDATE '+before.id+' -> '+c.id, id: c.id, before: before, targetId: editingId, undoable:true});
      showMsg('Record diperbarui: '+c.id+' (status: '+records[idx].status+').', records[idx].status==='VALID'?'ok':'warn');
      setEditMode(null);
      clearForm();
      renderAll();
    } else {
      if(linearSearchById(records, c.id) !== -1){
        showMsg('ID duplikat: '+c.id+'. Tambah dibatalkan.', 'err'); return;
      }
      records.push(c);
      pushAction({type:'ADD', label:'ADD '+c.id+' ('+c.nama_lokasi+')', id:c.id, undoable:true});
      showMsg('Record ditambah: '+c.id+' (status: '+c.status+').', c.status==='VALID'?'ok':'warn');
      clearForm();
      renderAll();
    }
  }

  function badNumericFields(){
    var bad=[];
    function check(id,label){
      var raw = trim(document.getElementById(id).value);
      if(raw==='') return; // missing allowed -> becomes DATA_INCOMPLETE
      var n = Number(raw);
      if(!isFiniteNum(n)) bad.push(label);
    }
    check('f_kebutuhan','kebutuhan');
    check('f_luas','luas_lahan');
    check('f_stok','stok');
    check('f_jarak','jarak');
    return bad;
  }

  function startEdit(id){
    var idx = linearSearchById(records, id);
    if(idx < 0){ showMsg('Record tidak ditemukan: '+id,'err'); return; }
    fillForm(records[idx]);
    setEditMode(id);
    clearMsg();
    showMsg('Mode edit aktif untuk '+id+'. Ubah field lalu klik "Simpan Perubahan".','warn');
    window.scrollTo({top: document.querySelector('.grid-2').offsetTop - 20, behavior:'smooth'});
  }

  function deleteRecord(id){
    var idx = linearSearchById(records, id);
    if(idx < 0){ showMsg('Record tidak ditemukan: '+id,'err'); return; }
    var before = cloneCandidate(records[idx]);
    records.splice(idx,1);
    pushAction({type:'DELETE', label:'DELETE '+id, id:id, before:before, undoable:true});
    if(editingId === id){ setEditMode(null); clearForm(); }
    showMsg('Record dihapus: '+id+'. (Bisa di-undo)', 'warn');
    renderAll();
  }

  // ====== UNDO (cermin action_stack.cpp semantics, simplified for web) ======
  function undoLast(){
    var a = popAction();
    if(!a){ showMsg('Riwayat kosong; tidak ada aksi untuk di-undo.','warn'); return; }
    if(!a.undoable){ showMsg('Aksi '+a.type+' tidak dapat di-undo.','warn'); return; }
    if(a.type === 'ADD'){
      // undo add: remove by id
      var idx = linearSearchById(records, a.id);
      if(idx>=0){ records.splice(idx,1); showMsg('Undo ADD: record '+a.id+' dihapus kembali.','ok'); }
      else { showMsg('Undo ADD gagal: record '+a.id+' tidak ditemukan.','err'); }
    } else if(a.type === 'UPDATE'){
      // undo update: restore before by targetId (the id after update)
      var idx2 = linearSearchById(records, a.targetId || a.id);
      if(idx2>=0){
        // if before.id conflicts with other record, still restore (C++ checks dup except target)
        var conflict = linearSearchById(records, a.before.id);
        if(conflict !== -1 && conflict !== idx2){ showMsg('Undo UPDATE gagal: ID lama bentrok.','err'); }
        else { records[idx2] = cloneCandidate(a.before); showMsg('Undo UPDATE: record '+a.before.id+' dipulihkan.','ok'); }
      } else {
        showMsg('Undo UPDATE gagal: record '+(a.targetId||a.id)+' tidak ditemukan.','err');
      }
    } else if(a.type === 'DELETE'){
      // undo delete: insert back if no duplicate
      if(linearSearchById(records, a.before.id) !== -1){ showMsg('Undo DELETE gagal: ID '+a.before.id+' sudah ada.','err'); }
      else { records.push(cloneCandidate(a.before)); showMsg('Undo DELETE: record '+a.before.id+' dipulihkan (ditambah di akhir).','ok'); }
    } else {
      showMsg('Aksi '+a.type+' tidak dapat di-undo.','warn');
    }
    setEditMode(null); clearForm();
    renderAll();
  }

  // ====== SEARCH / SORT / FILTER HANDLERS ======
  function handleSearchId(){
    var q = trim(document.getElementById('qId').value);
    if(isMissingToken(q)){ showMsg('Masukkan ID untuk pencarian.','warn'); return; }
    var idx = linearSearchById(records, q);
    if(idx < 0){
      view = {mode:'search', indices:[], sortKey:'none', label:'Hasil cari ID: '+q+' (tidak ditemukan)'};
      renderTable();
      showMsg('ID tidak ditemukan: '+q, 'warn');
    } else {
      view = {mode:'search', indices:[idx], sortKey:'none', label:'Hasil cari ID: '+q};
      renderTable();
      showMsg('Ditemukan: '+records[idx].id+' — '+records[idx].nama_lokasi, 'ok');
    }
  }
  function handleSearchName(){
    var q = trim(document.getElementById('qNama').value);
    if(isMissingToken(q)){ showMsg('Masukkan kata kunci nama.','warn'); return; }
    var idxs = linearSearchByNameContains(records, q);
    view = {mode:'search', indices:idxs, sortKey:'none', label:'Hasil cari nama: "'+q+'" ('+idxs.length+')'};
    renderTable();
    if(idxs.length===0) showMsg('Tidak ada nama yang mengandung "'+q+'".','warn');
    else showMsg('Ditemukan '+idxs.length+' record untuk "'+q+'".','ok');
  }
  function handleSort(){
    ensureComputed();
    var key = document.getElementById('sortKey').value;
    var list = getDisplayList();
    // sort a copy of references
    var arr = list.map(function(x){ return x.rec; });
    // we sort by building index list from current view
    if(key==='ranking') selectionSortByRanking(arr);
    else if(key==='defisit') selectionSortByDeficit(arr);
    else if(key==='id') selectionSortById(arr);
    else if(key==='jarak') selectionSortByJarak(arr);
    // map back to indices in records
    var indices = [];
    for(var i=0;i<arr.length;i++){
      // find index in records (by reference identity not possible after clone; use id)
      var ix = linearSearchById(records, arr[i].id);
      if(ix>=0) indices.push(ix);
    }
    view = {mode:'sorted', indices:indices, sortKey:key, label:'Urut: '+key};
    renderTable();
    showMsg('Tabel diurutkan (Selection Sort manual): '+key+'.','ok');
  }
  function showAll(){ view={mode:'all',indices:null,sortKey:'none',label:'Semua record'}; renderTable(); clearMsg(); }
  function showOnlyValid(){
    ensureComputed();
    var idxs=[]; for(var i=0;i<records.length;i++) if(records[i].status==='VALID') idxs.push(i);
    view={mode:'filter',indices:idxs,sortKey:'none',label:'Hanya VALID'}; renderTable(); showMsg('Menampilkan '+idxs.length+' record VALID.','ok');
  }
  function showOnlyExcluded(){
    ensureComputed();
    var idxs=[]; for(var i=0;i<records.length;i++) if(records[i].status!=='VALID') idxs.push(i);
    view={mode:'filter',indices:idxs,sortKey:'none',label:'Hanya dikecualikan'}; renderTable(); showMsg('Menampilkan '+idxs.length+' record dikecualikan.','warn');
  }

  // ====== WIRING ======
  function bind(){
    document.getElementById('formRecord').addEventListener('submit', handleSubmit);
    document.getElementById('btnBatalEdit').addEventListener('click', function(){ setEditMode(null); clearForm(); clearMsg(); });
    document.getElementById('btnUndo').addEventListener('click', undoLast);
    document.getElementById('btnHitung').addEventListener('click', function(){ renderAll(); showMsg('Skor M1/M2/final dan ranking diperbarui (30 record aktif).','ok'); });
    document.getElementById('btnReset').addEventListener('click', function(){ if(confirm('Muat ulang dataset asli 30 record? Perubahan lokal di halaman ini akan hilang.')){ loadDefaultDataset(); } });
    document.getElementById('btnCariId').addEventListener('click', handleSearchId);
    document.getElementById('btnCariNama').addEventListener('click', handleSearchName);
    document.getElementById('btnSort').addEventListener('click', handleSort);
    document.getElementById('btnTampilSemua').addEventListener('click', showAll);
    document.getElementById('btnHanyaValid').addEventListener('click', showOnlyValid);
    document.getElementById('btnHanyaExcluded').addEventListener('click', showOnlyExcluded);

    // delegate table actions
    document.getElementById('tableBody').addEventListener('click', function(e){
      var btn = e.target.closest('button[data-act]');
      if(!btn) return;
      var id = btn.getAttribute('data-id');
      var act = btn.getAttribute('data-act');
      if(act==='edit') startEdit(id);
      else if(act==='del'){ if(confirm('Hapus record '+id+'?')) deleteRecord(id); }
    });

    // enter on search inputs
    document.getElementById('qId').addEventListener('keydown', function(e){ if(e.key==='Enter'){ e.preventDefault(); handleSearchId(); } });
    document.getElementById('qNama').addEventListener('keydown', function(e){ if(e.key==='Enter'){ e.preventDefault(); handleSearchName(); } });
  }

  // ====== PARITY TEST HOOK (dipakai Node saat uji parity lokal) ======
  // Expose pure functions & a way to run scenarios without DOM.
  var K15 = {
    parseCsv: parseCsv, makeCandidate: makeCandidate, evaluateStatus: evaluateStatus,
    normalizeBenefit: normalizeBenefit, normalizeCost: normalizeCost,
    stageCategoryScore: stageCategoryScore, urgencyOrdinalScore: urgencyOrdinalScore,
    aggregateM1: aggregateM1, aggregateM2: aggregateM2, combineFinalScore: combineFinalScore,
    computeM1: computeM1, computeM2: computeM2, computeFinalScores: computeFinalScores,
    selectionSortByRanking: selectionSortByRanking, selectionSortByDeficit: selectionSortByDeficit,
    linearSearchById: linearSearchById, linearSearchByNameContains: linearSearchByNameContains,
    loadDefault: function(){ var rows=parseCsv(CSV_RAW); return rows.map(makeCandidate); },
    CSV_RAW: CSV_RAW
  };
  if(typeof window !== 'undefined') window.K15 = K15;
  if(typeof module !== 'undefined' && module.exports) module.exports = K15;

  // init DOM only in browser
  if(typeof document !== 'undefined' && document.getElementById('tableBody')){
    bind();
    loadDefaultDataset();
  }
})();
