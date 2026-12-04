// BismIllahIRRahmaanIRRaheem
/* graphics pipeline impl */

// 1 selects the commented reference implementation of this file's methods, 0 selects the original stubs.
#define SC_REFERENCE 1
#include <d3d11phonggraphicspipeline.h>

#ifdef SC_ALLOW_D3D11
#include <core/win32debug.h>
static uint32 g_VertexShaderBytecodePhong[548] = { 1128421444u, 2409545436u, 230295305u, 4142038753u, 2300482783u, 1u, 2192u, 6u, 56u, 620u,
1428u, 1552u, 1924u, 2040u, 963538753u, 556u, 556u, 4294836736u, 504u, 52u,
2359297u, 3145728u, 3145728u, 2359296u, 3145729u, 0u, 65540u, 0u, 0u, 4294836736u,
83886161u, 2685337605u, 1056964608u, 1065353216u, 0u, 0u, 33554463u, 2147483653u, 2416902144u, 33554463u,
2147549189u, 2416902145u, 33554463u, 2147614725u, 2416902146u, 33554433u, 2147549184u, 2684354565u, 50331653u, 2147876864u,
2147483648u, 2700607489u, 50331650u, 2147549185u, 2158624768u, 2153054208u, 50331653u, 2147876864u, 2147483648u, 2700607490u,
50331650u, 2147614721u, 2158624768u, 2153054208u, 50331653u, 2147876864u, 2147483648u, 2700607491u, 50331650u, 2147745793u,
2158624768u, 2153054208u, 50331653u, 2147680256u, 2147483648u, 2699952132u, 50331650u, 2148007937u, 2153054208u, 2147483648u,
67108868u, 2148466688u, 2418278400u, 2694119429u, 2691301381u, 50331657u, 3221487616u, 2162425857u, 2162425856u, 33554433u,
2147549185u, 2684354561u, 33554433u, 2147614721u, 2684354562u, 33554433u, 2147745793u, 2684354563u, 33554433u, 2148007937u,
2684354564u, 50331657u, 2147549185u, 2162425857u, 2162425856u, 33554433u, 2147549186u, 2689925121u, 33554433u, 2147614722u,
2689925122u, 33554433u, 2147745794u, 2689925123u, 33554433u, 2148007938u, 2689925124u, 50331657u, 2147614721u, 2162425858u,
2162425856u, 33554433u, 2147549186u, 2701066241u, 33554433u, 2147614722u, 2701066242u, 33554433u, 2147745794u, 2701066243u,
33554433u, 2148007938u, 2701066244u, 50331657u, 2147549184u, 2162425858u, 2162425856u, 67108868u, 3221422080u, 2147483648u,
2699296768u, 2162425857u, 33554433u, 3221749760u, 2147483648u, 33554433u, 3758292992u, 2430861313u, 33554433u, 3758555137u,
2430861312u, 33554433u, 3758555138u, 2430861314u, 65535u, 1380206675u, 800u, 65600u, 200u, 67108953u,
2133574u, 0u, 4u, 50331743u, 1052786u, 0u, 50331743u, 1052722u, 1u, 50331743u,
1052786u, 2u, 67108967u, 1057010u, 0u, 1u, 50331749u, 1056818u, 1u, 50331749u,
1056882u, 2u, 50331749u, 1056882u, 3u, 33554536u, 2u, 100663350u, 1048594u, 0u,
2129930u, 0u, 0u, 100663350u, 1048610u, 0u, 2129930u, 0u, 1u, 100663350u,
1048642u, 0u, 2129930u, 0u, 2u, 100663350u, 1048706u, 0u, 2129930u, 0u,
3u, 83886134u, 1048690u, 1u, 1053254u, 0u, 83886134u, 1048706u, 1u, 16385u,
1065353216u, 117440529u, 1056786u, 0u, 1052230u, 0u, 1052230u, 1u, 100663350u, 1048594u,
0u, 2129946u, 0u, 0u, 100663350u, 1048610u, 0u, 2129946u, 0u, 1u,
100663350u, 1048642u, 0u, 2129946u, 0u, 2u, 100663350u, 1048706u, 0u, 2129946u,
0u, 3u, 117440529u, 1056802u, 0u, 1052230u, 0u, 1052230u, 1u, 184549391u,
1048594u, 0u, 16386u, 1056964608u, 1056964608u, 0u, 0u, 2132710u, 0u, 0u,
184549391u, 1048610u, 0u, 16386u, 1056964608u, 1056964608u, 0u, 0u, 2132710u, 0u,
1u, 184549391u, 1048642u, 0u, 16386u, 1056964608u, 1056964608u, 0u, 0u, 2132710u,
0u, 2u, 184549391u, 1048706u, 0u, 16386u, 1056964608u, 1056964608u, 0u, 0u,
2132710u, 0u, 3u, 117440529u, 1056834u, 0u, 1052230u, 0u, 1052230u, 1u,
100663350u, 1048594u, 0u, 2129978u, 0u, 0u, 100663350u, 1048610u, 0u, 2129978u,
0u, 1u, 100663350u, 1048642u, 0u, 2129978u, 0u, 2u, 100663350u, 1048706u,
0u, 2129978u, 0u, 3u, 117440529u, 1056898u, 0u, 1052230u, 0u, 1052230u,
1u, 83886134u, 1056818u, 1u, 1052742u, 1u, 83886134u, 1056882u, 2u, 1053254u,
0u, 83886134u, 1056882u, 3u, 1053254u, 2u, 16777278u, 1413567571u, 116u, 26u,
2u, 0u, 7u, 8u, 0u, 0u, 1u, 0u, 0u, 0u,
0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 17u, 0u,
0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 1178944594u, 364u,
1u, 72u, 1u, 28u, 4294837248u, 2304u, 324u, 60u, 0u, 0u,
0u, 0u, 0u, 1u, 1u, 1702129225u, 1801539698u, 2880154368u, 60u, 2u,
96u, 128u, 0u, 0u, 144u, 0u, 64u, 2u, 168u, 0u,
184u, 64u, 64u, 0u, 308u, 0u, 1851880020u, 1919903347u, 1769234797u, 1632464495u,
2020176500u, 2880154368u, 196611u, 262148u, 0u, 0u, 1886218579u, 1766614380u, 1937008743u, 1936674816u,
1869182057u, 2880110702u, 196609u, 196609u, 0u, 0u, 1735287122u, 2880110693u, 196608u, 65537u,
0u, 0u, 1869377347u, 1934950514u, 2880110693u, 197u, 208u, 0u, 224u, 232u,
12u, 248u, 208u, 16u, 254u, 232u, 28u, 5u, 524289u, 262146u,
260u, 1919117645u, 1718580079u, 1378361460u, 1279795241u, 1394625619u, 1701077352u, 1866670194u, 1818849389u, 824210021u,
3223088u, 1313297225u, 108u, 3u, 8u, 80u, 0u, 0u, 3u, 0u,
1799u, 89u, 0u, 0u, 3u, 1u, 771u, 98u, 0u, 0u,
3u, 2u, 1799u, 1230196560u, 1313818964u, 1480938496u, 1380929347u, 1330511940u, 1279348050u, 2880154368u,
1313297231u, 144u, 4u, 8u, 104u, 0u, 1u, 3u, 0u, 15u,
116u, 0u, 0u, 3u, 1u, 3075u, 125u, 0u, 0u, 3u,
2u, 2055u, 134u, 0u, 0u, 3u, 3u, 2055u, 1348425299u, 1414091599u,
5132105u, 1129858388u, 1146244943u, 1397706752u, 1330205769u, 1330511950u, 1279348050u, 2880154368u, };

static uint32 g_PixelShaderBytecodePhong[941] = { 1128421444u, 3502704872u, 2047289933u, 3802051482u, 3154267298u, 1u, 3764u, 6u, 56u, 1080u,
2932u, 3056u, 3560u, 3712u, 963538753u, 1016u, 1016u, 4294902272u, 964u, 52u,
2621441u, 3407872u, 3407872u, 2359297u, 3407872u, 0u, 262144u, 5u, 0u, 4294902272u,
83886161u, 2685337605u, 3204448256u, 0u, 1065353216u, 1045220557u, 33554463u, 2147483648u, 2953248768u, 33554463u,
2147483648u, 2953248769u, 33554463u, 2147483648u, 2953248770u, 33554463u, 2415919104u, 2685339648u, 50331714u, 2148466688u,
2967732224u, 2699298816u, 50331650u, 2147942401u, 2984509441u, 2699296772u, 33554468u, 2147942402u, 2162425857u, 50331650u,
2147942401u, 2984509441u, 2699296770u, 50331656u, 2148007937u, 2162425857u, 2162425857u, 33554439u, 2148007938u, 2164195329u,
50331653u, 2147942401u, 2162425857u, 2164195330u, 33554468u, 2147942403u, 2967732226u, 50331656u, 2148007938u, 2179203073u,
2162425859u, 50331650u, 2148007938u, 2164195330u, 2164195330u, 67108868u, 2147942404u, 2162425859u, 2180972546u, 2179203073u,
50331656u, 2148007938u, 2162425857u, 2162425859u, 50331656u, 2148007939u, 2162425860u, 2162425858u, 50331659u, 2147549185u,
2164195331u, 2689925125u, 67108952u, 2148007939u, 2180972546u, 2689925125u, 2147483649u, 50331659u, 2147549185u, 2164195330u,
2689925125u, 50331653u, 2148007938u, 2701066242u, 2701066242u, 33554438u, 2148007938u, 2164195330u, 67108868u, 2148007938u,
2164195329u, 2164195330u, 2695495685u, 33554438u, 2148007938u, 2164195330u, 50331653u, 2148007939u, 2164195330u, 2164195331u,
67108868u, 2148007938u, 2147483649u, 2164195330u, 2164195331u, 33554433u, 2147680257u, 2699296773u, 50331650u, 2148007939u,
2147483649u, 2701066243u, 67108952u, 2147942404u, 2164195331u, 2699296771u, 2153054209u, 50331653u, 2147942404u, 2164195330u,
2162425860u, 50331650u, 2147942405u, 2984509441u, 2699296768u, 50331656u, 2148007938u, 2162425861u, 2162425861u, 33554439u,
2148007939u, 2164195330u, 50331653u, 2147942405u, 2164195331u, 2162425861u, 50331656u, 2148007939u, 2179203077u, 2162425859u,
50331650u, 2148007939u, 2164195331u, 2164195331u, 67108868u, 2147942406u, 2162425859u, 2180972547u, 2179203077u, 50331656u,
2148007940u, 2162425861u, 2162425859u, 50331656u, 2147745793u, 2162425862u, 2162425858u, 50331659u, 2147549186u, 2158624769u,
2689925125u, 67108952u, 2147745793u, 2180972548u, 2689925125u, 2147483650u, 50331659u, 2148007937u, 2164195332u, 2689925125u,
50331653u, 2148007940u, 2701066240u, 2701066240u, 33554438u, 2148007940u, 2164195332u, 67108868u, 2148007940u, 2164195330u,
2164195332u, 2695495685u, 33554438u, 2148007940u, 2164195332u, 50331653u, 2147745793u, 2158624769u, 2164195332u, 67108868u,
2148007940u, 2164195329u, 2164195332u, 2158624769u, 50331650u, 2147549185u, 2147483649u, 2701066241u, 67108952u, 2147942401u,
2147483649u, 2699296769u, 2153054209u, 67108868u, 2147942401u, 2164195332u, 2162425857u, 2162425860u, 50331658u, 2147549186u,
2147483649u, 2695495685u, 50331659u, 2147549187u, 2147483650u, 2701066245u, 50331658u, 2147549186u, 2153054209u, 2695495685u,
50331658u, 2147614722u, 2158624769u, 2695495685u, 50331659u, 2147745795u, 2153054210u, 2701066245u, 50331659u, 2147614723u,
2147483650u, 2701066245u, 50331653u, 2147942400u, 2162425856u, 2162425859u, 33554433u, 2148468736u, 2162425856u, 65535u,
1380206675u, 1844u, 64u, 461u, 67108953u, 2133574u, 0u, 9u, 50331738u, 1073152u,
0u, 67115096u, 1077248u, 0u, 21845u, 50335842u, 1052722u, 1u, 50335842u, 1052786u,
2u, 50335842u, 1052786u, 3u, 50331749u, 1057010u, 0u, 33554536u, 5u, 150994944u,
1048690u, 0u, 2148536902u, 65u, 2u, 2130502u, 0u, 8u, 117440528u, 1048706u,
0u, 1049158u, 0u, 1049158u, 0u, 83886148u, 1048706u, 0u, 1048634u, 0u,
117440568u, 1048690u, 0u, 1052662u, 0u, 1049158u, 0u, 150994944u, 1048690u, 1u,
2148536902u, 65u, 2u, 2130502u, 0u, 6u, 117440528u, 1048706u, 0u, 1049158u,
1u, 1049158u, 1u, 83886148u, 1048706u, 1u, 1048634u, 0u, 117440568u, 1048690u,
1u, 1052662u, 1u, 1049158u, 1u, 117440528u, 1048706u, 1u, 1053254u, 3u,
1053254u, 3u, 83886148u, 1048706u, 1u, 1048634u, 1u, 117440568u, 1048690u, 2u,
1052662u, 1u, 1053254u, 3u, 134217744u, 1048706u, 1u, 2148532806u, 65u, 1u,
1049158u, 2u, 117440512u, 1048706u, 1u, 1048634u, 1u, 1048634u, 1u, 184549426u,
1048690u, 3u, 1049158u, 2u, 2148536310u, 65u, 1u, 2148532806u, 65u, 1u,
117440528u, 1048594u, 1u, 1049158u, 1u, 1049158u, 2u, 117440528u, 1048610u, 1u,
1049158u, 3u, 1049158u, 0u, 117440564u, 1048610u, 1u, 1048602u, 1u, 16385u,
0u, 117440561u, 1048642u, 1u, 16385u, 0u, 1048586u, 1u, 117440513u, 1048626u,
1u, 1048646u, 1u, 1051302u, 1u, 150995000u, 1048642u, 1u, 2129978u, 0u,
6u, 2129978u, 0u, 6u, 117440526u, 1048706u, 0u, 1048634u, 0u, 1048618u,
1u, 117440512u, 1048706u, 0u, 1048634u, 0u, 16385u, 1065353216u, 167772174u, 1048706u,
0u, 16386u, 1065353216u, 1065353216u, 1065353216u, 1065353216u, 1048634u, 0u, 117440568u, 1048610u,
1u, 1048634u, 0u, 1048602u, 1u, 150994994u, 1048706u, 0u, 1048586u, 1u,
1048634u, 0u, 1048602u, 1u, 134217757u, 1048594u, 1u, 2129978u, 0u, 7u,
16385u, 1056964608u, 117440513u, 1048594u, 1u, 1048586u, 1u, 16385u, 1065353216u, 134217784u,
1048690u, 1u, 1048582u, 1u, 2130502u, 0u, 7u, 117440568u, 1048690u, 1u,
1052662u, 0u, 1049158u, 1u, 150994944u, 1048690u, 3u, 2148536902u, 65u, 2u,
2130502u, 0u, 4u, 117440528u, 1048706u, 0u, 1049158u, 3u, 1049158u, 3u,
83886148u, 1048706u, 1u, 1048634u, 0u, 117440568u, 1048690u, 3u, 1052662u, 1u,
1049158u, 3u, 134217744u, 1048706u, 1u, 2148532806u, 65u, 3u, 1049158u, 2u,
117440512u, 1048706u, 1u, 1048634u, 1u, 1048634u, 1u, 184549426u, 1048690u, 4u,
1049158u, 2u, 2148536310u, 65u, 1u, 2148532806u, 65u, 3u, 117440528u, 1048706u,
1u, 1049158u, 3u, 1049158u, 2u, 117440528u, 1048594u, 0u, 1049158u, 4u,
1049158u, 0u, 117440564u, 1048594u, 0u, 1048586u, 0u, 16385u, 0u, 117440561u,
1048610u, 0u, 16385u, 0u, 1048634u, 1u, 117440513u, 1048642u, 0u, 1048634u,
1u, 1048602u, 0u, 117440513u, 1048594u, 0u, 1048586u, 0u, 1048602u, 0u,
150995000u, 1048610u, 0u, 2129978u, 0u, 4u, 2129978u, 0u, 4u, 117440526u,
1048610u, 0u, 1048634u, 0u, 1048602u, 0u, 117440512u, 1048610u, 0u, 1048602u,
0u, 16385u, 1065353216u, 167772174u, 1048610u, 0u, 16386u, 1065353216u, 1065353216u, 1065353216u,
1065353216u, 1048602u, 0u, 117440568u, 1048594u, 0u, 1048602u, 0u, 1048586u, 0u,
150994994u, 1048594u, 0u, 1048618u, 0u, 1048602u, 0u, 1048586u, 0u, 134217757u,
1048610u, 0u, 2129978u, 0u, 5u, 16385u, 1056964608u, 117440513u, 1048610u, 0u,
1048602u, 0u, 16385u, 1065353216u, 134217784u, 1048802u, 0u, 1049942u, 0u, 2132230u,
0u, 5u, 150994994u, 1048690u, 0u, 1048582u, 0u, 1050518u, 0u, 1049158u,
1u, 167772211u, 1048690u, 0u, 1049158u, 0u, 16386u, 1065353216u, 1065353216u, 1065353216u,
0u, 167772212u, 1048690u, 0u, 1049158u, 0u, 16386u, 1045220557u, 1045220557u, 1045220557u,
0u, 150995013u, 1048818u, 1u, 1052742u, 1u, 1080902u, 0u, 1073152u, 0u,
117440568u, 1056882u, 0u, 1049158u, 0u, 1049158u, 1u, 83886134u, 1056898u, 0u,
1048634u, 1u, 16777278u, 1413567571u, 116u, 58u, 5u, 0u, 4u, 50u,
0u, 5u, 1u, 0u, 0u, 0u, 0u, 0u, 0u, 1u,
0u, 0u, 0u, 0u, 1u, 0u, 0u, 0u, 0u, 0u,
0u, 0u, 0u, 0u, 1178944594u, 496u, 1u, 156u, 3u, 28u,
4294902784u, 2304u, 456u, 124u, 3u, 0u, 0u, 0u, 0u, 1u,
1u, 134u, 2u, 5u, 4u, 4294967295u, 0u, 1u, 13u, 144u,
0u, 0u, 0u, 0u, 0u, 1u, 1u, 1632853863u, 1701605485u, 1600585842u,
1954047316u, 6648437u, 1702129225u, 1801539698u, 2880154368u, 144u, 3u, 180u, 144u, 0u,
0u, 252u, 0u, 64u, 0u, 276u, 0u, 292u, 64u, 64u,
2u, 416u, 0u, 432u, 128u, 12u, 2u, 440u, 0u, 1851880020u,
1919903347u, 1769234797u, 1632464495u, 2020176500u, 2880154368u, 196611u, 262148u, 0u, 0u, 1886218579u,
1766614380u, 1937008743u, 1936674816u, 1869182057u, 2880110702u, 196609u, 196609u, 0u, 0u, 1735287122u,
2880110693u, 196608u, 65537u, 0u, 0u, 1869377347u, 1934950514u, 2880110693u, 305u, 316u,
0u, 332u, 340u, 12u, 356u, 316u, 16u, 362u, 340u, 28u,
5u, 524289u, 262146u, 368u, 1348827461u, 2868933487u, 196609u, 196609u, 0u, 0u,
1919117645u, 1718580079u, 1378361460u, 1279795241u, 1394625619u, 1701077352u, 1866670194u, 1818849389u, 824210021u, 3223088u,
1313297225u, 144u, 4u, 8u, 104u, 0u, 1u, 3u, 0u, 15u,
116u, 0u, 0u, 3u, 1u, 771u, 125u, 0u, 0u, 3u,
2u, 1799u, 134u, 0u, 0u, 3u, 3u, 1799u, 1348425299u, 1414091599u,
5132105u, 1129858388u, 1146244943u, 1397706752u, 1330205769u, 1330511950u, 1279348050u, 2880154368u, 1313297231u, 44u,
1u, 8u, 32u, 0u, 0u, 3u, 0u, 15u, 1415534163u, 1162302017u,
2880110676u, };
namespace scythe {
	bool D3D11PhongPipeline::Create(IGraphicsDevice* aiRegistoire)
	{
		SC_DISMISS_SMART_CHECK(aiRegistoire != NULL, "Invalid graphics device fed into the phong pipeline implementation");
		{
			i_Sampler = NULL;
			i_Texture = NULL;
			i_VertexShader = NULL;
			i_PixelShader = NULL;
			i_InputLayout = NULL;
			i_ConstantBuffer = NULL;
			m_ConstantBufferData = {};
			m_EyePosition = {};
		}
		i_Device = (D3D11GraphicsDevice*)aiRegistoire;
		ID3D11Device* i_D3DDevice = static_cast<ID3D11Device*>(i_Device->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE));
		SC_WIN32_DISMISS_SMART_CHECK(i_D3DDevice->CreateVertexShader(g_VertexShaderBytecodePhong, sizeof(g_VertexShaderBytecodePhong), NULL, &i_VertexShader), "Phong vertex shader creation failed");
		SC_WIN32_DISMISS_SMART_CHECK(i_D3DDevice->CreatePixelShader(g_PixelShaderBytecodePhong, sizeof(g_PixelShaderBytecodePhong), NULL, &i_PixelShader), "Phong pixel shader creation failed");
		{
			D3D11_INPUT_ELEMENT_DESC m_InputLayoutDesc[3] = {};
			m_InputLayoutDesc[0].SemanticName = "POSITION";
			m_InputLayoutDesc[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
			m_InputLayoutDesc[1].SemanticName = "TEXCOORD";
			m_InputLayoutDesc[1].Format = DXGI_FORMAT_R32G32_FLOAT;
			m_InputLayoutDesc[1].AlignedByteOffset = 12;
			m_InputLayoutDesc[2].SemanticName = "NORMAL";
			m_InputLayoutDesc[2].Format = DXGI_FORMAT_R32G32B32_FLOAT;
			m_InputLayoutDesc[2].AlignedByteOffset = 20;
			SC_WIN32_DISMISS_SMART_CHECK(i_D3DDevice->CreateInputLayout(m_InputLayoutDesc, 3, g_VertexShaderBytecodePhong, sizeof(g_VertexShaderBytecodePhong), &i_InputLayout), "Phong input layout creation failed");
		}
		{
			D3D11_BUFFER_DESC m_ConstantBufferDesc = {};
			m_ConstantBufferDesc.ByteWidth = (UINT)sizeof(m_ConstantBufferData);
			m_ConstantBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
			D3D11_SUBRESOURCE_DATA m_InitialData = {};
			m_InitialData.pSysMem = &m_ConstantBufferData;
			SC_WIN32_DISMISS_SMART_CHECK(i_D3DDevice->CreateBuffer(&m_ConstantBufferDesc, &m_InitialData, &i_ConstantBuffer), "Phong constant buffer creation failed");
		}
		{
			D3D11_TEXTURE2D_DESC m_TextureDesc = {};
			m_TextureDesc.Width = static_cast<UINT>(i_Device->GetViewport().Width);
			m_TextureDesc.Height = static_cast<UINT>(i_Device->GetViewport().Height);
			m_TextureDesc.MipLevels = 1;
			m_TextureDesc.ArraySize = 1;
			m_TextureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			m_TextureDesc.SampleDesc.Count = 1;
			m_TextureDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
			SC_WIN32_DISMISS_SMART_CHECK(i_D3DDevice->CreateTexture2D(&m_TextureDesc, NULL, &i_RenderTexture), "Phong GBuffer creation failed");
		}
		{
			SC_WIN32_DISMISS_SMART_CHECK(i_D3DDevice->CreateShaderResourceView(i_RenderTexture, NULL, &i_RenderTextureView), "Phong GBuffer SRV creation failed");
		}
		{
			SC_WIN32_DISMISS_SMART_CHECK(i_D3DDevice->CreateRenderTargetView(i_RenderTexture, NULL, &i_RenderTargetView), "Phong GBuffer RTV creation failed");
		}
//#if SC_REFERENCE
		{
			/* the target is rendered over the master target every frame, so it starts from the clear color */
			D3D11Context m_Context = i_Device->GetContext();
			const float4 m_ClearColor = i_Device->GetFloat4(::scythe::D3D11_GRAPHICS_DEVICE_FLOAT4_TO_GET::D3D11_GRAPHICS_DEVICE_CLEAR_COLOR);
			m_Context.i_Context->ClearRenderTargetView(i_RenderTargetView, &m_ClearColor.x);
		}
//#endif // SC_REFERENCE
		return true;
	}
}
// recreates the render texture and its views when the viewport size changes
// returns true when the render target is usable (false while minimized or on failure)
SC_SPECIAL_STATIC bool OnViewportResize(ID3D11Device* aiDevice, ID3D11DeviceContext* aiContext, const float32* aClearColor, UINT aWidth, UINT aHeight, ID3D11Texture2D** apiRenderTexture, ID3D11ShaderResourceView** apiRenderTextureView, ID3D11RenderTargetView** apiRenderTargetView) {
	if (!aWidth || !aHeight)
	{
		return false;
	}
	D3D11_TEXTURE2D_DESC m_TextureDesc;
	(*apiRenderTexture)->GetDesc(&m_TextureDesc);
	if (!(m_TextureDesc.Width == aWidth && m_TextureDesc.Height == aHeight)) // TODO: abstract this through the window interface
	{
		m_TextureDesc.Width = aWidth;
		m_TextureDesc.Height = aHeight;
		ID3D11Texture2D* i_NewTexture;
		ID3D11ShaderResourceView* i_NewTextureView;
		ID3D11RenderTargetView* i_NewTargetView;
		if (FAILED(aiDevice->CreateTexture2D(&m_TextureDesc, NULL, &i_NewTexture))) {
			SC_SMART_CHECK(false, "Failed to create the render texture during resize");
		}
		if (FAILED(aiDevice->CreateShaderResourceView(i_NewTexture, NULL, &i_NewTextureView))) {
			i_NewTexture->Release();
			SC_SMART_CHECK(false, "Failed to create the render texture view during resize");
		}
		if (FAILED(aiDevice->CreateRenderTargetView(i_NewTexture, NULL, &i_NewTargetView))) {
			i_NewTextureView->Release();
			i_NewTexture->Release();
			SC_SMART_CHECK(false, "Failed to create the render target view during resize");
		}
		aiContext->ClearRenderTargetView(i_NewTargetView, aClearColor);
		(*apiRenderTargetView)->Release();
		(*apiRenderTextureView)->Release();
		(*apiRenderTexture)->Release();
		*apiRenderTexture = i_NewTexture;
		*apiRenderTextureView = i_NewTextureView;
		*apiRenderTargetView = i_NewTargetView;
	}
	return true;
}
//#if SC_REFERENCE
/* the scene passes the final matrix (projection * view * model), column-major, and the base class holds the lock here */
void scythe::D3D11PhongPipeline::ReactionForTransformChange()
{
	m_ConstantBufferData.TransformationMatrix = m_Transform;
}
//#endif // SC_REFERENCE
#if SC_REFERENCE
void scythe::D3D11PhongPipeline::SetLights(const std::vector<LIGHT_METADATA>& aMetadata)
{
	/* the pixel shader loops over exactly MaxLights entries */
	if (aMetadata.size() > MaxLights) {
		SC_SMART_CHECK(false, "Phong pipeline supports at most 2 lights");
		return;
	}
	SC_WRITE_LOCK(h_GeneralMutex);
	m_Lights = aMetadata;
	/* unused slots stay zeroed, so Use is 0 and the shader skips them */
	memset(m_ConstantBufferData.SimpleLights, 0, sizeof(m_ConstantBufferData.SimpleLights));
	for (size_t m_Index = 0; m_Index < aMetadata.size(); m_Index++) {
		/* range is the distance the light reaches - a tiny one (the old 0.1) leaves everything dark */
		SC_SMART_CHECK(aMetadata[m_Index].Range > 0.0f, "Phong light range must be positive");
		m_ConstantBufferData.SimpleLights[m_Index].Position = aMetadata[m_Index].Position;
		m_ConstantBufferData.SimpleLights[m_Index].Range = aMetadata[m_Index].Range;
		m_ConstantBufferData.SimpleLights[m_Index].Color = aMetadata[m_Index].Color;
		m_ConstantBufferData.SimpleLights[m_Index].Use = 1.0f;
	}
}
#else
void scythe::D3D11PhongPipeline::SetLights(const std::vector<LIGHT_METADATA>& aMetadata)
{
	// forward rendering is when only one pass is used to render the scene, but because of FL_9_1 constraints forward rendering is limited to 2 lights due to the 96 FP instruction limit
	SC_SMART_CHECK(aMetadata.size() <= MaxLights, "Forward phong pipeline supports at most 2 lights");
	SC_WRITE_LOCK(h_GeneralMutex);
	m_Lights = aMetadata;
	memset(m_ConstantBufferData.SimpleLights, 0, sizeof(m_ConstantBufferData.SimpleLights));
	uint32 m_Index = 0;
	for (const LIGHT_METADATA& /* just as a note using auto is dumb */ m_Light : aMetadata) {
		SC_SMART_CHECK(m_Light.Range > 0.0f, "Phong light range must be positive"); /* range is always a distance and distances are always positive and have a direction */
		m_ConstantBufferData.SimpleLights[m_Index].Position = m_Light.Position;
		m_ConstantBufferData.SimpleLights[m_Index].Range = m_Light.Range;
		m_ConstantBufferData.SimpleLights[m_Index].Color = m_Light.Color;
		m_ConstantBufferData.SimpleLights[m_Index].Use = 1.0f; /* use means if the shader should use the light in rendering - due to the infinite-thread system of GPUs I do not use an if statement, but a multiply with the color (color * use) */
		m_Index++;
	}
}
#endif // SC_REFERENCE
#if SC_REFERENCE
void scythe::D3D11PhongPipeline::Render(std::function<void()> ahDraw, bool aDepthEnabled)
{
	/* SetDepth takes the context lock itself, so it has to come before this function takes it */
	i_Device->SetDepth(aDepthEnabled);
	{
		SC_WRITE_LOCK(h_GeneralMutex);
		D3D11Context m_Context = i_Device->GetContext();
		ID3D11DeviceContext* i_D3DContext = m_Context.i_Context;
		const D3D11_VIEWPORT m_Viewport = i_Device->GetViewport();
		const float4 m_ClearColor = i_Device->GetFloat4(::scythe::D3D11_GRAPHICS_DEVICE_FLOAT4_TO_GET::D3D11_GRAPHICS_DEVICE_CLEAR_COLOR);
		if (!OnViewportResize(static_cast<ID3D11Device*>(i_Device->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE)), i_D3DContext, &m_ClearColor.x, static_cast<UINT>(m_Viewport.Width), static_cast<UINT>(m_Viewport.Height), &i_RenderTexture, &i_RenderTextureView, &i_RenderTargetView)) {
			return;
		}
		m_ConstantBufferData.EyePos = m_EyePosition;
		i_D3DContext->UpdateSubresource(i_ConstantBuffer, 0, NULL, &m_ConstantBufferData, 0, 0);
		i_D3DContext->OMSetRenderTargets(1, &i_RenderTargetView, static_cast<ID3D11DepthStencilView*>(i_Device->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_DEPTH_STENCIL_VIEW)));
		i_D3DContext->IASetInputLayout(i_InputLayout);
		i_D3DContext->VSSetShader(i_VertexShader, NULL, 0);
		i_D3DContext->PSSetShader(i_PixelShader, NULL, 0);
		i_D3DContext->VSSetConstantBuffers(0, 1, &i_ConstantBuffer);
		i_D3DContext->PSSetConstantBuffers(0, 1, &i_ConstantBuffer);
		i_D3DContext->PSSetShaderResources(0, 1, &i_Texture);
		i_D3DContext->PSSetSamplers(0, 1, &i_Sampler);
	}
	/* both locks are released here, because the draw callback takes the context lock itself */
	ahDraw();
}
#else
void scythe::D3D11PhongPipeline::Render(std::function<void()> ahDraw, bool aDepthEnabled)
{
	i_Device->SetDepth(aDepthEnabled);
	{
		SC_WRITE_LOCK(h_GeneralMutex);
		D3D11Context m_Context = i_Device->GetContext();
		const D3D11_VIEWPORT m_Viewport = i_Device->GetViewport();
		const float4 m_ClearColor = i_Device->GetFloat4(::scythe::D3D11_GRAPHICS_DEVICE_FLOAT4_TO_GET::D3D11_GRAPHICS_DEVICE_CLEAR_COLOR);
		if (!OnViewportResize(static_cast<ID3D11Device*>(i_Device->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE)), m_Context.i_Context, &m_ClearColor.x, static_cast<UINT>(m_Viewport.Width), static_cast<UINT>(m_Viewport.Height), &i_RenderTexture, &i_RenderTextureView, &i_RenderTargetView)) {
			return;
		} /* since the depth buffer is resized BEFORE Update we must also resize the RTV and its corresponding friends */
		if ((abs(m_ConstantBufferData.EyePos.x - m_EyePosition.x) > 0.01f) || (abs(m_ConstantBufferData.EyePos.y - m_EyePosition.y) > 0.01f) || (abs(m_ConstantBufferData.EyePos.z - m_EyePosition.z) > 0.01f)) {
			m_ConstantBufferData.EyePos = m_EyePosition; // TODO: add cbuffer update event
		}
		m_Context.i_Context->UpdateSubresource(i_ConstantBuffer, 0, NULL, &m_ConstantBufferData, 0, 0);
		m_Context.i_Context->OMSetRenderTargets(1, &i_RenderTargetView, static_cast<ID3D11DepthStencilView*>(i_Device->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_DEPTH_STENCIL_VIEW)));
		m_Context.i_Context->IASetInputLayout(i_InputLayout);
		m_Context.i_Context->VSSetShader(i_VertexShader, NULL, 0);
		m_Context.i_Context->PSSetShader(i_PixelShader, NULL, 0);
		m_Context.i_Context->VSSetConstantBuffers(0, 1, &i_ConstantBuffer);
		m_Context.i_Context->PSSetConstantBuffers(0, 1, &i_ConstantBuffer);
		m_Context.i_Context->PSSetShaderResources(0, 1, &i_Texture);
		m_Context.i_Context->PSSetSamplers(0, 1, &i_Sampler);
	}
	ahDraw();
}
#endif // SC_REFERENCE
#if SC_REFERENCE
/* copies the private target into the master target, then clears it for the next frame */
void scythe::D3D11PhongPipeline::Update()
{
	/* Reset takes the context lock itself */
	i_Device->Reset();
	SC_WRITE_LOCK(h_GeneralMutex);
	D3D11Context m_Context = i_Device->GetContext();
	const D3D11_VIEWPORT m_Viewport = i_Device->GetViewport();
	const float4 m_ClearColor = i_Device->GetFloat4(::scythe::D3D11_GRAPHICS_DEVICE_FLOAT4_TO_GET::D3D11_GRAPHICS_DEVICE_CLEAR_COLOR);
	if (!OnViewportResize(static_cast<ID3D11Device*>(i_Device->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE)), m_Context.i_Context, &m_ClearColor.x, static_cast<UINT>(m_Viewport.Width), static_cast<UINT>(m_Viewport.Height), &i_RenderTexture, &i_RenderTextureView, &i_RenderTargetView)) {
		return;
	}
	ID3D11Resource* i_MasterTexture = NULL;
	static_cast<ID3D11RenderTargetView*>(i_Device->GetPointer(::scythe::D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_MASTER_RTV))->GetResource(&i_MasterTexture);
	m_Context.i_Context->CopyResource(i_MasterTexture, i_RenderTexture);
	i_MasterTexture->Release();
	m_Context.i_Context->ClearRenderTargetView(i_RenderTargetView, &m_ClearColor.x);
}
#else
void scythe::D3D11PhongPipeline::Update()
{
	i_Device->Reset();
	SC_WRITE_LOCK(h_GeneralMutex);
	D3D11Context m_Context = i_Device->GetContext();
	const D3D11_VIEWPORT m_Viewport = i_Device->GetViewport();
	const float4 m_ClearColor = i_Device->GetFloat4(D3D11_GRAPHICS_DEVICE_FLOAT4_TO_GET::D3D11_GRAPHICS_DEVICE_CLEAR_COLOR);
	OnViewportResize(static_cast<ID3D11Device*>(i_Device->GetPointer(D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_D3D11_DEVICE)), m_Context.i_Context, &m_ClearColor.x, static_cast<UINT>(m_Viewport.Width), static_cast<UINT>(m_Viewport.Height), &i_RenderTexture, &i_RenderTextureView, &i_RenderTargetView);
	ID3D11Resource* i_MasterTexture = NULL;
	static_cast<ID3D11RenderTargetView*>(i_Device->GetPointer(D3D11_GRAPHICS_DEVICE_POINTER_TO_GET::D3D11_GRAPHICS_DEVICE_MASTER_RTV))->GetResource(&i_MasterTexture);
	m_Context.i_Context->CopyResource(i_MasterTexture, i_RenderTexture);
	i_MasterTexture->Release(); /* releases OUR reference */
	m_Context.i_Context->ClearRenderTargetView(i_RenderTargetView, &m_ClearColor.x); /* so we eliminate the reason for a BeginFrame */
}
#endif // SC_REFERENCE
namespace scythe {
	void D3D11PhongPipeline::Dismiss()
	{
		if (i_RenderTargetView) i_RenderTargetView->Release();
		if (i_RenderTextureView) i_RenderTextureView->Release();
		if (i_RenderTexture) i_RenderTexture->Release();
		if (i_ConstantBuffer) i_ConstantBuffer->Release();
		if (i_InputLayout) i_InputLayout->Release();
		if (i_PixelShader) i_PixelShader->Release();
		if (i_VertexShader) i_VertexShader->Release();
		delete this;
	}
}
#endif // SC_ALLOW_D3D11
