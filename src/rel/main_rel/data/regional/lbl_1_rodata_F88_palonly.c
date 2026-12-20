/* PAL fragment (M-160, pal_split): the PAL-only .rodata run 0xF88..0x2B98 of main_rel, PAL retail bytes as typed C (f32 / f64 /
   u32 words by their dtk class, strings, pointer tables with the retail relocation targets), so the host reads the retail values; data scaffold,
   not game code. Placed by `pal_split` (explicit PAL addresses): no USA counterpart. Objects another source already defines for the host are
   MWCC only. */
#include "types.h"

typedef struct { u32 m0; u8 m1[4]; u32 m2; u8 m3[28]; u32 m4[6]; f64 m5; } PalRo_lbl_1_rodata_F88;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_F88_size[(sizeof(PalRo_lbl_1_rodata_F88) == 72) ? 1 : -1];
#endif
#pragma pack(push, 4)
typedef struct { f32 m0[2]; f64 m1; f32 m2; } PalRo_lbl_1_rodata_10C0;
#pragma pack(pop)
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_10C0_size[(sizeof(PalRo_lbl_1_rodata_10C0) == 20) ? 1 : -1];
#endif
typedef struct { f64 m0; u8 m1[4]; u32 m2; f64 m3; } PalRo_lbl_1_rodata_10E0;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_10E0_size[(sizeof(PalRo_lbl_1_rodata_10E0) == 24) ? 1 : -1];
#endif
#pragma pack(push, 4)
typedef struct { f64 m0; u8 *m1; u8 m2[4]; u8 *m3; u8 m4[4]; u8 *m5; u8 m6[4]; u8 *m7; u8 m8[4]; u8 *m9; u8 m10[4]; u8 *m11; u8 m12[4]; u8 *m13; u8 m14[4]; u8 *m15; u8 m16[4]; u8 *m17; u8 m18[4]; u8 *m19; u8 m20[4]; u8 *m21; u8 m22[4]; u8 *m23; u8 m24[4]; u8 *m25; u8 m26[4]; u8 *m27; u8 m28[4]; u8 *m29; u8 m30[4]; u8 *m31; u8 m32[4]; u8 *m33; u8 m34[4]; u8 *m35; u8 m36[4]; u8 *m37; u8 m38[4]; u8 *m39; u8 m40[4]; u8 *m41; u8 m42[4]; u8 *m43; u8 m44[4]; u8 *m45; u8 m46[4]; u8 *m47; u8 m48[4]; u8 *m49; u8 m50[4]; u8 *m51; u8 m52[4]; u8 *m53; u8 m54[4]; u8 *m55; u8 m56[4]; u8 *m57; u8 m58[4]; u8 *m59; u8 m60[4]; u8 *m61; u8 m62[4]; u8 *m63; u8 m64[4]; u8 *m65; u8 m66[4]; u8 *m67; u8 m68[4]; u8 *m69; u8 m70[4]; u8 *m71; u8 m72[4]; u8 *m73; u8 m74[4]; u8 *m75; u8 m76[4]; u8 *m77; u8 m78[4]; u8 *m79; u8 m80[4]; u8 *m81; u8 m82[4]; u8 *m83; u8 m84[4]; u8 *m85; u8 m86[4]; u8 *m87; u8 m88[4]; u8 *m89; u8 m90[4]; u8 *m91; u8 m92[4]; u8 *m93; u8 m94[4]; u8 *m95; u8 m96[4]; u8 *m97; u8 m98[4]; u8 *m99; u8 m100[4]; u8 *m101; u8 m102[4]; u8 *m103; u8 m104[4]; u8 *m105; u8 m106[4]; u8 *m107; u8 m108[4]; u8 *m109; u8 m110[4]; u8 *m111; u8 m112[4]; u8 *m113; u8 m114[4]; u8 *m115; u8 m116[4]; u8 *m117; u8 m118[4]; u8 *m119; u8 m120[4]; u8 *m121; u8 m122[4]; u8 *m123; u8 m124[4]; u8 *m125; u8 m126[4]; u8 *m127; u8 m128[4]; u8 *m129; u8 m130[4]; u8 *m131; u8 m132[4]; u8 *m133; u8 m134[4]; u8 *m135; u8 m136[4]; u8 *m137; u8 m138[4]; u8 *m139; u8 m140[4]; u8 *m141; u8 m142[4]; u8 *m143; u8 m144[4]; u8 *m145; u8 m146[4]; u8 *m147; u8 m148[4]; u8 *m149; u8 m150[4]; u8 *m151; u8 m152[4]; u8 *m153; u8 m154[4]; u8 *m155; u8 m156[4]; u8 *m157; u8 m158[4]; u8 *m159; u8 m160[4]; u8 *m161; u8 m162[4]; u8 *m163; u8 m164[4]; u8 *m165; u8 m166[4]; u8 *m167; u8 m168[4]; u8 *m169; u8 m170[4]; u8 *m171; u8 m172[4]; u8 *m173; u8 m174[4]; u8 *m175; u8 m176[4]; u8 *m177; u8 m178[4]; u8 *m179; u8 m180[4]; u8 *m181; u8 m182[4]; u8 *m183; u8 m184[4]; u8 *m185; u8 m186[4]; u8 *m187; u8 m188[4]; u8 *m189; u8 m190[4]; u8 *m191; u8 m192[4]; u8 *m193; u8 m194[4]; u8 *m195; u8 m196[4]; u8 *m197; u8 m198[4]; u8 *m199; u8 m200[4]; u8 *m201; u8 m202[4]; u8 *m203; u8 m204[4]; u8 *m205; u8 m206[4]; u8 *m207; u8 m208[4]; u8 *m209; u8 m210[4]; u8 *m211; u8 m212[4]; u8 *m213; u8 m214[4]; u8 *m215; u8 m216[4]; u8 *m217; u8 m218[4]; u8 *m219; u8 m220[4]; u8 *m221; u8 m222[4]; u8 *m223; u8 m224[4]; u8 *m225; u8 m226[4]; u8 *m227; u8 m228[4]; u8 *m229; u8 m230[4]; u8 *m231; u8 m232[4]; u8 *m233; u8 m234[4]; u8 *m235; u8 m236[4]; u8 *m237; u8 m238[4]; u8 *m239; u8 m240[4]; u8 *m241; u8 m242[4]; u8 *m243; u8 m244[4]; u8 *m245; u8 m246[4]; u8 *m247; u8 m248[4]; u8 *m249; u8 m250[4]; u8 *m251; u8 m252[4]; u8 *m253; u8 m254[4]; u8 *m255; u8 m256[4]; u8 *m257; u8 m258[4]; u8 *m259; u8 m260[4]; u8 *m261; u8 m262[4]; u8 *m263; u8 m264[4]; u8 *m265; u8 m266[4]; u8 *m267; u8 m268[4]; u8 *m269; u8 m270[4]; u8 *m271; u8 m272[4]; u8 *m273; u8 m274[4]; u8 *m275; u8 m276[4]; u8 *m277; u8 m278[4]; u8 *m279; u8 m280[4]; u8 *m281; u8 m282[4]; u8 *m283; u8 m284[4]; u8 *m285; u8 m286[4]; u8 *m287; u8 m288[4]; u8 *m289; u8 m290[4]; u8 *m291; u8 m292[4]; u8 *m293; u8 m294[4]; u8 *m295; u8 m296[4]; u8 *m297; u8 m298[4]; u8 *m299; u8 m300[4]; u8 *m301; u8 m302[4]; u8 *m303; u8 m304[4]; u8 *m305; u8 m306[4]; u8 *m307; u8 m308[4]; u8 *m309; u8 m310[4]; u8 *m311; u8 m312[4]; u8 *m313; u8 m314[4]; u8 *m315; u32 m316; u8 *m317; u8 m318[4]; u8 *m319; u8 m320[4]; u8 *m321; u8 m322[4]; u8 *m323; u8 m324[4]; u8 *m325; u8 m326[4]; u8 *m327; u8 m328[4]; u8 *m329; u8 m330[4]; u8 *m331; u8 m332[4]; u8 *m333; u8 m334[4]; u8 *m335; u8 m336[4]; u8 *m337; u8 m338[4]; u8 *m339; u8 m340[4]; u8 *m341; u8 m342[4]; u8 *m343; u8 m344[4]; u8 *m345; u32 m346; u8 *m347; u8 m348[4]; u8 *m349; u8 m350[4]; u8 *m351; u8 m352[4]; u8 *m353; u8 m354[4]; u8 *m355; u8 m356[4]; u8 *m357; u8 m358[4]; u8 *m359; u8 m360[4]; u8 *m361; u8 m362[4]; u8 *m363; u8 m364[4]; u8 *m365; u8 m366[4]; u8 *m367; u8 m368[4]; u8 *m369; u8 m370[4]; u8 *m371; u8 m372[4]; u8 *m373; u8 m374[4]; u8 *m375; u32 m376; u8 *m377; u8 m378[4]; u8 *m379; u8 m380[4]; u8 *m381; u8 m382[4]; u8 *m383; u8 m384[4]; u8 *m385; u8 m386[4]; u8 *m387; u8 m388[4]; u8 *m389; u8 m390[4]; u8 *m391; u8 m392[4]; u8 *m393; u8 m394[4]; u8 *m395; u8 m396[4]; u8 *m397; u8 m398[4]; u8 *m399; u8 m400[4]; u8 *m401; u8 m402[4]; u8 *m403; u8 m404[4]; u8 *m405; u8 m406[4]; u8 *m407; u8 m408[4]; u8 *m409; u8 m410[4]; u8 *m411; u8 m412[4]; u8 *m413; u8 m414[4]; u8 *m415; u8 m416[4]; u8 *m417; u8 m418[4]; u8 *m419; u8 m420[4]; u8 *m421; u8 m422[4]; u8 *m423; u8 m424[4]; u8 *m425; u8 m426[4]; u8 *m427; u8 m428[4]; u8 *m429; u32 m430; u8 *m431; u8 m432[4]; u8 *m433; u8 m434[4]; u8 *m435; u8 m436[4]; u8 *m437; u8 m438[4]; u8 *m439; u8 m440[4]; u8 *m441; u8 m442[4]; u8 *m443; u8 m444[4]; u8 *m445; u8 m446[4]; u8 *m447; u8 m448[4]; u8 *m449; u8 m450[4]; u8 *m451; u8 m452[4]; u8 *m453; u8 m454[4]; u8 *m455; u8 m456[4]; u8 *m457; u8 m458[4]; u8 *m459; u8 m460[4]; u8 *m461; u8 m462[4]; u8 *m463; u8 m464[4]; u8 *m465; u8 m466[4]; u8 *m467; u8 m468[4]; u8 *m469; u8 m470[4]; u8 *m471; u8 m472[4]; u8 *m473; u8 m474[4]; u8 *m475; u8 m476[4]; u8 *m477; u8 m478[4]; u8 *m479; u8 m480[4]; u8 *m481; u8 m482[4]; u8 *m483; u32 m484; u8 *m485; u8 m486[4]; u8 *m487; u8 m488[4]; u8 *m489; u8 m490[4]; u8 *m491; u8 m492[4]; u8 *m493; u8 m494[4]; u8 *m495; u8 m496[4]; u8 *m497; u8 m498[4]; u8 *m499; u8 m500[4]; u8 *m501; u8 m502[4]; u8 *m503; u8 m504[4]; u8 *m505; u8 m506[4]; u8 *m507; u8 m508[4]; u8 *m509; u8 m510[4]; u8 *m511; u8 m512[4]; u8 *m513; u8 m514[4]; u8 *m515; u8 m516[4]; u8 *m517; u8 m518[4]; u8 *m519; u8 m520[4]; u8 *m521; u8 m522[4]; u8 *m523; u8 m524[4]; u8 *m525; u8 m526[4]; u8 *m527; u8 m528[4]; u8 *m529; u8 m530[4]; u8 *m531; u8 m532[4]; u8 *m533; u8 m534[4]; u8 *m535; u8 m536[4]; u8 *m537; u32 m538; u8 *m539; u8 m540[4]; u8 *m541; u8 m542[4]; u8 *m543; u8 m544[4]; u8 *m545; u8 m546[4]; u8 *m547; u8 m548[4]; u8 *m549; u8 m550[4]; u8 *m551; u8 m552[4]; u8 *m553; u8 m554[4]; u8 *m555; u8 m556[4]; u8 *m557; u8 m558[4]; u8 *m559; u8 m560[4]; u8 *m561; u8 m562[4]; u8 *m563; u32 m564; u8 *m565; u8 m566[4]; u8 *m567; u8 m568[4]; u8 *m569; u8 m570[4]; u8 *m571; u8 m572[4]; u8 *m573; u8 m574[4]; u8 *m575; u8 m576[4]; u8 *m577; u8 m578[4]; u8 *m579; u8 m580[4]; u8 *m581; u8 m582[4]; u8 *m583; u8 m584[4]; u8 *m585; u8 m586[4]; u8 *m587; u8 m588[4]; u8 *m589; u8 m590[4]; u8 *m591; u8 m592[4]; u8 *m593; u8 m594[4]; u8 *m595; u8 m596[4]; u8 *m597; u8 m598[4]; u8 *m599; u8 m600[4]; u8 *m601; u8 m602[4]; u8 *m603; u8 m604[4]; u8 *m605; u8 m606[4]; u8 *m607; u8 m608[4]; u8 *m609; u8 m610[4]; u8 *m611; u8 m612[4]; u8 *m613; u8 m614[4]; u8 *m615; u8 m616[4]; u8 *m617; u8 m618[4]; u8 *m619; u8 m620[4]; u8 *m621; u8 m622[4]; u8 *m623; u8 m624[4]; u8 *m625; u8 m626[4]; u8 *m627; u8 m628[4]; u8 *m629; u8 m630[4]; u8 *m631; u8 m632[4]; u8 *m633; u8 m634[4]; u8 *m635; u8 m636[4]; u8 *m637; u8 m638[4]; u8 *m639; u8 m640[4]; u8 *m641; u8 m642[4]; u8 *m643; u8 m644[4]; u8 *m645; u8 m646[4]; u8 *m647; u8 m648[4]; u8 *m649; u8 m650[4]; u8 *m651; u8 m652[4]; u8 *m653; u8 m654[4]; u8 *m655; u8 m656[4]; u8 *m657; u8 m658[4]; u8 *m659; u8 m660[4]; u8 *m661; u32 m662; u8 *m663; u8 m664[4]; u8 *m665; u8 m666[4]; u8 *m667; u8 m668[4]; u8 *m669; u8 m670[4]; u8 *m671; u8 m672[4]; u8 *m673; u8 m674[4]; u8 *m675; u8 m676[4]; u8 *m677; u8 m678[4]; u8 *m679; u8 m680[4]; u8 *m681; u8 m682[4]; u8 *m683; u8 m684[4]; u8 *m685; u8 m686[4]; u8 *m687; u8 m688[4]; u8 *m689; u8 m690[4]; u8 *m691; u8 m692[4]; u8 *m693; u8 m694[4]; u8 *m695; u8 m696[4]; u8 *m697; u8 m698[4]; u8 *m699; u8 m700[4]; u8 *m701; u8 m702[4]; u8 *m703; u8 m704[4]; u8 *m705; u8 m706[4]; u8 *m707; u8 m708[4]; u8 *m709; u8 m710[4]; u8 *m711; u8 m712[4]; u8 *m713; u8 m714[4]; u8 *m715; u8 m716[4]; u8 *m717; u8 m718[4]; u8 *m719; u8 m720[4]; u8 *m721; u8 m722[4]; u8 *m723; u8 m724[4]; u8 *m725; u8 m726[4]; u8 *m727; u8 m728[4]; u8 *m729; u8 m730[4]; u8 *m731; u8 m732[4]; u8 *m733; u8 m734[4]; u8 *m735; u8 m736[4]; u8 *m737; u8 m738[4]; u8 *m739; u8 m740[4]; u8 *m741; u8 m742[4]; u8 *m743; u8 m744[4]; u8 *m745; u8 m746[4]; u8 *m747; u8 m748[4]; u8 *m749; u8 m750[4]; u8 *m751; u8 m752[4]; u8 *m753; u8 m754[4]; u8 *m755; u8 m756[4]; u8 *m757; u32 m758; u8 *m759; u8 m760[4]; u8 *m761; u8 m762[4]; u8 *m763; u8 m764[4]; u8 *m765; u8 m766[4]; u8 *m767; u8 m768[4]; u8 *m769; u8 m770[4]; u8 *m771; u8 m772[4]; u8 *m773; u8 m774[4]; u8 *m775; u8 m776[4]; u8 *m777; u8 m778[4]; u8 *m779; u8 m780[4]; u8 *m781; u8 m782[4]; u8 *m783; u8 m784[4]; u8 *m785; u32 m786; u8 *m787; u8 m788[4]; u8 *m789; u8 m790[4]; u8 *m791; u8 m792[4]; u8 *m793; u8 m794[4]; u8 *m795; u8 m796[4]; u8 *m797; u8 m798[4]; u8 *m799; u8 m800[4]; u8 *m801; u8 m802[4]; u8 *m803; u8 m804[4]; u8 *m805; u8 m806[4]; u8 *m807; u8 m808[4]; u8 *m809; u8 m810[4]; u8 *m811; u8 m812[4]; u8 *m813; u32 m814; u8 *m815; u8 m816[4]; u8 *m817; u8 m818[4]; u8 *m819; u8 m820[4]; u8 *m821; u8 m822[4]; u8 *m823; u8 m824[4]; u8 *m825; u8 m826[4]; u8 *m827; u8 m828[4]; u8 *m829; u8 m830[4]; u8 *m831; u8 m832[4]; u8 *m833; u8 m834[4]; u8 *m835; u8 m836[4]; u8 *m837; u8 m838[4]; u8 *m839; u8 m840[4]; u8 *m841; u32 m842; u8 *m843; u8 m844[4]; u8 *m845; u8 m846[4]; u8 *m847; u8 m848[4]; u8 *m849; u8 m850[4]; u8 *m851; u8 m852[4]; u8 *m853; u8 m854[4]; u8 *m855; u8 m856[4]; u8 *m857; u8 m858[4]; u8 *m859; u8 m860[4]; u8 *m861; u8 m862[4]; u8 *m863; u8 m864[4]; u8 *m865; u8 m866[4]; u8 *m867; u8 m868[4]; u8 *m869; u8 m870[4]; u8 *m871; u8 m872[4]; u8 *m873; u8 m874[4]; u8 *m875; u8 m876[4]; u8 *m877; u8 m878[4]; u8 *m879; u8 m880[4]; u8 *m881; u8 m882[4]; u8 *m883; u8 m884[4]; u8 *m885; u8 m886[4]; u8 *m887; u8 m888[4]; u8 *m889; u8 m890[4]; u8 *m891; u8 m892[4]; u8 *m893; u8 m894[4]; u8 *m895; u8 m896[4]; u8 *m897; u8 m898[4]; u8 *m899; u8 m900[4]; u8 *m901; u8 m902[4]; u8 *m903; u8 m904[4]; u8 *m905; u8 m906[4]; u8 *m907; u8 m908[4]; u8 *m909; u8 m910[4]; u8 *m911; u8 m912[4]; u8 *m913; u8 m914[4]; u8 *m915; u8 m916[4]; u8 *m917; u8 m918[4]; u8 *m919; u8 m920[4]; u8 *m921; u8 m922[4]; u8 *m923; u8 m924[4]; u8 *m925; u8 m926[4]; u8 *m927; u8 m928[4]; u8 *m929; u8 m930[4]; u8 *m931; u8 m932[4]; u8 *m933; u8 m934[4]; u8 *m935; u8 m936[4]; u8 *m937; u8 m938[4]; u8 *m939; u8 m940[4]; u8 *m941; u8 m942[4]; u8 *m943; u8 m944[4]; u8 *m945; u8 m946[4]; u8 *m947; u8 m948[4]; u8 *m949; u8 m950[4]; u8 *m951; u8 m952[4]; u8 *m953; u8 m954[4]; u8 *m955; u8 m956[4]; u8 *m957; u8 m958[4]; u8 *m959; u8 m960[4]; u8 *m961; u8 m962[4]; u8 *m963; u8 m964[4]; u8 *m965; u8 m966[4]; u8 *m967; u8 m968[4]; u8 *m969; u8 m970[4]; u8 *m971; u8 m972[4]; u8 *m973; u8 m974[4]; u8 *m975; u8 m976[4]; u8 *m977; u8 m978[4]; u8 *m979; u8 m980[4]; u8 *m981; u8 m982[4]; u8 *m983; u8 m984[4]; u8 *m985; u8 m986[4]; u8 *m987; u8 m988[4]; u8 *m989; u8 m990[4]; u8 *m991; u8 m992[4]; u8 *m993; u8 m994[4]; u8 *m995; u8 m996[4]; u8 *m997; u8 m998[4]; u8 *m999; u8 m1000[4]; u8 *m1001; u8 m1002[4]; u8 *m1003; u8 m1004[4]; u8 *m1005; u8 m1006[4]; u8 *m1007; u8 m1008[4]; u8 *m1009; u8 m1010[4]; u8 *m1011; u8 m1012[4]; u8 *m1013; u8 m1014[4]; u8 *m1015; u8 m1016[4]; u8 *m1017; u8 m1018[4]; u8 *m1019; u8 m1020[4]; u8 *m1021; u8 m1022[4]; u8 *m1023; u8 m1024[4]; u8 *m1025; u32 m1026; u8 *m1027; u8 m1028[4]; u8 *m1029; u8 m1030[4]; u8 *m1031; u8 m1032[4]; u8 *m1033; u8 m1034[4]; u8 *m1035; u8 m1036[4]; u8 *m1037; u8 m1038[4]; u8 *m1039; u8 m1040[4]; u8 *m1041; u8 m1042[4]; u8 *m1043; u8 m1044[4]; u8 *m1045; u8 m1046[4]; u8 *m1047; u8 m1048[4]; u8 *m1049; u8 m1050[4]; u8 *m1051; u8 m1052[4]; u8 *m1053; u8 m1054[4]; u8 *m1055; u8 m1056[4]; u8 *m1057; u8 m1058[4]; u8 *m1059; u8 m1060[4]; u8 *m1061; u8 m1062[4]; u8 *m1063; u8 m1064[4]; u8 *m1065; u8 m1066[4]; u8 *m1067; u8 m1068[4]; u8 *m1069; u8 m1070[4]; u8 *m1071; u8 m1072[4]; u8 *m1073; u8 m1074[4]; u8 *m1075; u8 m1076[4]; u8 *m1077; u8 m1078[4]; u8 *m1079; u8 m1080[4]; u8 *m1081; u8 m1082[4]; u8 *m1083; u8 m1084[4]; u8 *m1085; u8 m1086[4]; u8 *m1087; u8 m1088[4]; u8 *m1089; u8 m1090[4]; u8 *m1091; u8 m1092[4]; u8 *m1093; u8 m1094[4]; u8 *m1095; u8 m1096[4]; u8 *m1097; u8 m1098[4]; u8 *m1099; u8 m1100[4]; u8 *m1101; u8 m1102[4]; u8 *m1103; u8 m1104[4]; u8 *m1105; u8 m1106[4]; u8 *m1107; u8 m1108[4]; u8 *m1109; u8 m1110[4]; u8 *m1111; u8 m1112[4]; u8 *m1113; u8 m1114[4]; u8 *m1115; u8 m1116[4]; u8 *m1117; u8 m1118[4]; u8 *m1119; u8 m1120[4]; u8 *m1121; u8 m1122[4]; u8 *m1123; u8 m1124[4]; u8 *m1125; u8 m1126[4]; u8 *m1127; u8 m1128[4]; u8 *m1129; u8 m1130[4]; u8 *m1131; u8 m1132[4]; u8 *m1133; u8 m1134[4]; u8 *m1135; u8 m1136[4]; u8 *m1137; u8 m1138[4]; u8 *m1139; u8 m1140[4]; u8 *m1141; u8 m1142[4]; u8 *m1143; u8 m1144[4]; u8 *m1145; u8 m1146[4]; u8 *m1147; u8 m1148[4]; u8 *m1149; u8 m1150[4]; u8 *m1151; u8 m1152[4]; u8 *m1153; u8 m1154[4]; u8 *m1155; u8 m1156[4]; u8 *m1157; u8 m1158[4]; u8 *m1159; u8 m1160[4]; u8 *m1161; u8 m1162[4]; u8 *m1163; u8 m1164[4]; u8 *m1165; u8 m1166[4]; u8 *m1167; u8 m1168[4]; u8 *m1169; u8 m1170[4]; u8 *m1171; u8 m1172[4]; u8 *m1173; u8 m1174[4]; u8 *m1175; u8 m1176[4]; u8 *m1177; u8 m1178[4]; u8 *m1179; u8 m1180[4]; u8 *m1181; u8 m1182[4]; u8 *m1183; u8 m1184[4]; u8 *m1185; u8 m1186[4]; u8 *m1187; u8 m1188[4]; u8 *m1189; u8 m1190[4]; u8 *m1191; u8 m1192[4]; u8 *m1193; u8 m1194[4]; u8 *m1195; u8 m1196[4]; u8 *m1197; u8 m1198[4]; u8 *m1199; u8 m1200[4]; u8 *m1201; u8 m1202[4]; u8 *m1203; u8 m1204[4]; u8 *m1205; u8 m1206[4]; u8 *m1207; u8 m1208[4]; u8 *m1209; u8 m1210[4]; u8 *m1211; u8 m1212[4]; u8 *m1213; u32 m1214; u8 *m1215; u8 m1216[4]; u8 *m1217; u8 m1218[4]; u8 *m1219; u8 m1220[4]; u8 *m1221; u8 m1222[4]; u8 *m1223; u8 m1224[4]; u8 *m1225; u8 m1226[4]; u8 *m1227; u8 m1228[4]; u8 *m1229; u8 m1230[4]; u8 *m1231; u8 m1232[4]; u8 *m1233; u8 m1234[4]; u8 *m1235; u8 m1236[4]; u8 *m1237; u8 m1238[4]; u8 *m1239; u8 m1240[4]; u8 *m1241; u8 m1242[4]; u8 *m1243; u8 m1244[4]; u8 *m1245; u8 m1246[4]; u8 *m1247; u8 m1248[4]; u8 *m1249; u8 m1250[4]; u8 *m1251; u8 m1252[4]; u8 *m1253; u8 m1254[4]; u8 *m1255; u8 m1256[4]; u8 *m1257; u8 m1258[4]; u8 *m1259; u8 m1260[4]; u8 *m1261; u8 m1262[4]; u8 *m1263; u8 m1264[4]; u8 *m1265; u8 m1266[4]; u8 *m1267; u8 m1268[4]; u8 *m1269; u8 m1270[4]; u8 *m1271; u8 m1272[4]; u8 *m1273; u8 m1274[4]; u8 *m1275; u8 m1276[4]; u8 *m1277; u8 m1278[4]; u8 *m1279; u8 m1280[4]; u8 *m1281; u8 m1282[4]; u8 *m1283; u8 m1284[4]; u8 *m1285; u8 m1286[4]; u8 *m1287; u8 m1288[4]; u8 *m1289; u8 m1290[4]; u8 *m1291; u8 m1292[4]; u8 *m1293; u8 m1294[4]; u8 *m1295; u8 m1296[4]; u8 *m1297; u8 m1298[4]; u8 *m1299; u8 m1300[4]; u8 *m1301; u8 m1302[4]; u8 *m1303; u8 m1304[4]; u8 *m1305; u8 m1306[4]; u8 *m1307; u8 m1308[4]; u8 *m1309; u8 m1310[4]; u8 *m1311; u8 m1312[4]; u8 *m1313; u8 m1314[4]; u8 *m1315; u8 m1316[4]; u8 *m1317; u8 m1318[4]; u8 *m1319; u8 m1320[4]; u8 *m1321; u8 m1322[4]; u8 *m1323; u8 m1324[4]; u8 *m1325; u8 m1326[4]; u8 *m1327; u8 m1328[4]; u8 *m1329; u8 m1330[4]; u8 *m1331; u8 m1332[4]; u8 *m1333; u8 m1334[4]; u8 *m1335; u8 m1336[4]; u8 *m1337; u8 m1338[4]; u8 *m1339; u8 m1340[4]; u8 *m1341; u8 m1342[4]; u8 *m1343; u8 m1344[4]; u8 *m1345; u8 m1346[4]; u8 *m1347; u8 m1348[4]; u8 *m1349; u8 m1350[4]; u8 *m1351; u8 m1352[4]; u8 *m1353; u8 m1354[4]; u8 *m1355; u8 m1356[4]; u8 *m1357; u8 m1358[4]; u8 *m1359; u8 m1360[4]; u8 *m1361; u8 m1362[4]; u8 *m1363; u8 m1364[4]; u8 *m1365; u8 m1366[4]; u8 *m1367; u8 m1368[4]; u8 *m1369; u8 m1370[4]; u8 *m1371; u8 m1372[4]; u8 *m1373; u8 m1374[4]; u8 *m1375; u8 m1376[4]; u8 *m1377; u8 m1378[4]; u8 *m1379; u8 m1380[4]; u8 *m1381; u8 m1382[4]; u8 *m1383; u32 m1384; u8 *m1385; u8 m1386[4]; u8 *m1387; u8 m1388[4]; u8 *m1389; u8 m1390[4]; u8 *m1391; u8 m1392[4]; u8 *m1393; u8 m1394[4]; u8 *m1395; u8 m1396[4]; u8 *m1397; u8 m1398[4]; u8 *m1399; u8 m1400[4]; u8 *m1401; u8 m1402[4]; u8 *m1403; u8 m1404[4]; u8 *m1405; u8 m1406[4]; u8 *m1407; u8 m1408[4]; u8 *m1409; u8 m1410[4]; u8 *m1411; u8 m1412[4]; u8 *m1413; u8 m1414[4]; u8 *m1415; u8 m1416[4]; u8 *m1417; u8 m1418[4]; u8 *m1419; u8 m1420[4]; u8 *m1421; u8 m1422[4]; u8 *m1423; u8 m1424[4]; u8 *m1425; u8 m1426[4]; u8 *m1427; u8 m1428[4]; u8 *m1429; u8 m1430[4]; u8 *m1431; u8 m1432[4]; u8 *m1433; u8 m1434[4]; u8 *m1435; u8 m1436[4]; u8 *m1437; u8 m1438[4]; u8 *m1439; u8 m1440[4]; u8 *m1441; u8 m1442[4]; u8 *m1443; u8 m1444[4]; u8 *m1445; u8 m1446[4]; u8 *m1447; u8 m1448[4]; u8 *m1449; u8 m1450[4]; u8 *m1451; u8 m1452[4]; u8 *m1453; u8 m1454[4]; u8 *m1455; u8 m1456[4]; u8 *m1457; u8 m1458[4]; u8 *m1459; u8 m1460[4]; u8 *m1461; u8 m1462[4]; u8 *m1463; u8 m1464[4]; u8 *m1465; u8 m1466[4]; u8 *m1467; u8 m1468[4]; u8 *m1469; u8 m1470[4]; u8 *m1471; u8 m1472[4]; u8 *m1473; u8 m1474[4]; u8 *m1475; u8 m1476[4]; u8 *m1477; u8 m1478[4]; u8 *m1479; u8 m1480[4]; u8 *m1481; u8 m1482[4]; u8 *m1483; u8 m1484[4]; u8 *m1485; u8 m1486[4]; u8 *m1487; u8 m1488[4]; u8 *m1489; u8 m1490[4]; u8 *m1491; u8 m1492[4]; u8 *m1493; u8 m1494[4]; u8 *m1495; u8 m1496[4]; u8 *m1497; u8 m1498[4]; u8 *m1499; u8 m1500[4]; u8 *m1501; u8 m1502[4]; u8 *m1503; u8 m1504[4]; u8 *m1505; u8 m1506[4]; u8 *m1507; u8 m1508[4]; u8 *m1509; u8 m1510[4]; u8 *m1511; u8 m1512[4]; u8 *m1513; u8 m1514[4]; u8 *m1515; u8 m1516[4]; u8 *m1517; u8 m1518[4]; u8 *m1519; u8 m1520[4]; u8 *m1521; u8 m1522[4]; u8 *m1523; u8 m1524[4]; u8 *m1525; u8 m1526[4]; u8 *m1527; u8 m1528[4]; u8 *m1529; u8 m1530[4]; u8 *m1531; u8 m1532[4]; u8 *m1533; u8 m1534[4]; u8 *m1535; u8 m1536[4]; u8 *m1537; u8 m1538[4]; u8 *m1539; u8 m1540[4]; u8 *m1541; u8 m1542[4]; u8 *m1543; u8 m1544[4]; u8 *m1545; u8 m1546[4]; u8 *m1547; u8 m1548[4]; u8 *m1549; u8 m1550[4]; u8 *m1551; u8 m1552[4]; u8 *m1553; u32 m1554[6]; } PalRo_lbl_1_rodata_10F8;
#pragma pack(pop)
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_10F8_size[(sizeof(PalRo_lbl_1_rodata_10F8) == 6244) ? 1 : -1];
#endif
typedef struct { f32 m0[3]; u8 m1[32]; f32 m2[5]; } PalRo_lbl_1_rodata_295C;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_295C_size[(sizeof(PalRo_lbl_1_rodata_295C) == 64) ? 1 : -1];
#endif
typedef struct { f32 m0[11]; u8 m1[4]; f32 m2[5]; } PalRo_lbl_1_rodata_26B8;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_26B8_size[(sizeof(PalRo_lbl_1_rodata_26B8) == 68) ? 1 : -1];
#endif
typedef struct { f32 m0[12]; u32 m1; f32 m2; u8 m3[4]; f32 m4[7]; } PalRo_lbl_1_rodata_26F8;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_26F8_size[(sizeof(PalRo_lbl_1_rodata_26F8) == 88) ? 1 : -1];
#endif
#pragma pack(push, 4)
typedef struct { f64 m0; u32 m1; } PalRo_lbl_1_rodata_2758;
#pragma pack(pop)
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_2758_size[(sizeof(PalRo_lbl_1_rodata_2758) == 12) ? 1 : -1];
#endif
typedef struct { f32 m0[2]; f64 m1; f32 m2[2]; } PalRo_lbl_1_rodata_2788;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_2788_size[(sizeof(PalRo_lbl_1_rodata_2788) == 24) ? 1 : -1];
#endif
typedef struct { u8 m0[4]; u32 m1[2]; u8 m2[4]; u32 m3[2]; u8 m4[4]; u32 m5[2]; u8 m6[4]; u32 m7[2]; u8 m8[4]; u32 m9[2]; u8 m10[4]; u32 m11[2]; u8 m12[4]; u32 m13[2]; u8 m14[4]; u32 m15[2]; u8 m16[4]; u32 m17[2]; u8 m18[4]; u32 m19[2]; u8 *m20[4]; } PalRo_lbl_1_rodata_2A98;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_2A98_size[(sizeof(PalRo_lbl_1_rodata_2A98) == 136) ? 1 : -1];
#endif
typedef struct { f32 m0; u8 m1[4]; f32 m2[4]; f64 m3; f32 m4[4]; f64 m5; } PalRo_lbl_1_rodata_282C;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_282C_size[(sizeof(PalRo_lbl_1_rodata_282C) == 56) ? 1 : -1];
#endif
typedef struct { f32 m0[7]; u8 m1[4]; f32 m2[2]; } PalRo_lbl_1_rodata_2B70;
#ifdef __MWERKS__
typedef char PalRo_lbl_1_rodata_2B70_size[(sizeof(PalRo_lbl_1_rodata_2B70) == 40) ? 1 : -1];
#endif

extern char lbl_1_data_1C4D8[];
extern char lbl_1_data_1C4DC[];
extern char lbl_1_data_1C4E0[];
extern char lbl_1_data_1C4E4[];
extern char lbl_1_data_1C4E8[];
extern char lbl_1_data_1C4EC[];
extern char lbl_1_data_1C4F0[];
extern char lbl_1_data_1C4F4[];
extern char lbl_1_data_1C4F8[];
extern char lbl_1_data_1C4FC[];
extern char lbl_1_data_1C500[];
extern char rgn_lbl_1_data_1C504[];
extern char rgn_lbl_1_data_1C508[];
extern char lbl_1_data_1C50C[];
extern char lbl_1_data_1C510[];
extern char lbl_1_data_1C514[];
extern char lbl_1_data_1C518[];
extern char lbl_1_data_1C51C[];
extern char lbl_1_data_1C520[];
extern char lbl_1_data_1C524[];
extern char lbl_1_data_1C528[];
extern char lbl_1_data_1C52C[];
extern char lbl_1_data_1C530[];
extern char lbl_1_data_1C534[];
extern char lbl_1_data_1C538[];
extern char lbl_1_data_1C53C[];
extern char lbl_1_data_1C540[];
extern char lbl_1_data_1C544[];
extern char lbl_1_data_1C548[];
extern char lbl_1_data_1C54C[];
extern char lbl_1_data_1C550[];
extern char lbl_1_data_1C554[];
extern char lbl_1_data_1C558[];
extern char lbl_1_data_1C55C[];
extern char lbl_1_data_1C560[];
extern char lbl_1_data_1C564[];
extern char lbl_1_data_1C568[];
extern char lbl_1_data_1C56C[];
extern char lbl_1_data_1C570[];
extern char lbl_1_data_1C574[];
extern char lbl_1_data_1C578[];
extern char lbl_1_data_1C57C[];
extern char lbl_1_data_1C580[];
extern char lbl_1_data_1C584[];
extern char lbl_1_data_1C588[];
extern char lbl_1_data_1C58C[];
extern char lbl_1_data_1C590[];
extern char lbl_1_data_1C594[];
extern char lbl_1_data_1C598[];
extern char lbl_1_data_1C59C[];
extern char lbl_1_data_1C5A0[];
extern char lbl_1_data_1C5A4[];
extern char lbl_1_data_1C5A8[];
extern char lbl_1_data_1C5AC[];
extern char lbl_1_data_1C5B0[];
extern char lbl_1_data_1C5B4[];
extern char lbl_1_data_1C5B8[];
extern char lbl_1_data_1C5BC[];
extern char lbl_1_data_1C5C0[];
extern char lbl_1_data_1C5C4[];
extern char lbl_1_data_1C5C8[];
extern char lbl_1_data_1C5CC[];
extern char lbl_1_data_1C5D0[];
extern char lbl_1_data_1C5D4[];
extern char lbl_1_data_1C5D8[];
extern char rgn_lbl_1_data_1C5DC[];
extern char lbl_1_data_1C5E0[];
extern char lbl_1_data_1C5E4[];
extern char lbl_1_data_1C5E8[];
extern char rgn_lbl_1_data_1C5EC[];
extern char lbl_1_data_1C5F0[];
extern char lbl_1_data_1C5F4[];
extern char lbl_1_data_1C5F8[];
extern char lbl_1_data_1C5FC[];
extern char lbl_1_data_1C600[];
extern char lbl_1_data_1C604[];
extern char lbl_1_data_1C608[];
extern char lbl_1_data_1C60C[];
extern char lbl_1_data_1C610[];
extern char lbl_1_data_1C614[];
extern char lbl_1_data_1C618[];
extern char lbl_1_data_1C61C[];
extern char lbl_1_data_1C620[];
extern char lbl_1_data_1C624[];
extern char lbl_1_data_1C628[];
extern char lbl_1_data_1C62C[];
extern char lbl_1_data_1C630[];
extern char lbl_1_data_1C634[];
extern char lbl_1_data_1C638[];
extern char lbl_1_data_1C63C[];
extern char lbl_1_data_1C640[];
extern char lbl_1_data_1C644[];
extern char lbl_1_data_1C648[];
extern char lbl_1_data_1C64C[];
extern char rgn_lbl_1_data_1C650[];
extern char lbl_1_data_1C654[];
extern char lbl_1_data_1C658[];
extern char lbl_1_data_1C65C[];
extern char rgn_lbl_1_data_1C660[];
extern char lbl_1_data_1C664[];
extern char lbl_1_data_1C668[];
extern char lbl_1_data_1C66C[];
extern char rgn_lbl_1_data_1C670[];
extern char lbl_1_data_1C674[];
extern char lbl_1_data_1C678[];
extern char lbl_1_data_1C67C[];
extern char lbl_1_data_1C680[];
extern char lbl_1_data_1C684[];
extern char lbl_1_data_1C688[];
extern char rgn_lbl_1_data_1C68C[];
extern char lbl_1_data_1C690[];
extern char lbl_1_data_1C694[];
extern char rgn_lbl_1_data_1C698[];
extern char lbl_1_data_1C69C[];
extern char lbl_1_data_1C6A0[];
extern char lbl_1_data_1C6A4[];
extern char lbl_1_data_1C6A8[];
extern char lbl_1_data_1C6AC[];
extern char lbl_1_data_1C6B0[];
extern char lbl_1_data_1C6B4[];
extern char lbl_1_data_1C6B8[];
extern char lbl_1_data_1C6BC[];
extern char lbl_1_data_1C6C0[];
extern char lbl_1_data_1C6C4[];
extern char lbl_1_data_1C6C8[];
extern char lbl_1_data_1C6CC[];
extern char lbl_1_data_1C6D0[];
extern char lbl_1_data_1C6D4[];
extern char lbl_1_data_1C6D8[];
extern char lbl_1_data_1C6DC[];
extern char lbl_1_data_1C6E0[];
extern char lbl_1_data_1C6E4[];
extern char lbl_1_data_1C6E8[];
extern char lbl_1_data_1C6EC[];
extern char lbl_1_data_1C6F0[];
extern char lbl_1_data_1C6F4[];
extern char lbl_1_data_1C6F8[];
extern char lbl_1_data_1C6FC[];
extern char lbl_1_data_1C700[];
extern char lbl_1_data_1C704[];
extern char lbl_1_data_1C708[];
extern char lbl_1_data_1C70C[];
extern char lbl_1_data_1C710[];
extern char lbl_1_data_1C714[];
extern char lbl_1_data_1C718[];
extern char lbl_1_data_1C71C[];
extern char lbl_1_data_1C720[];
extern char lbl_1_data_1C724[];
extern char lbl_1_data_1C728[];
extern char lbl_1_data_1C72C[];
extern char lbl_1_data_1C730[];
extern char lbl_1_data_1C734[];
extern char lbl_1_data_1C738[];
extern char lbl_1_data_1C73C[];
extern char lbl_1_data_1C740[];
extern char lbl_1_data_1C744[];
extern char lbl_1_data_1C748[];
extern char lbl_1_data_1C74C[];
extern char lbl_1_data_1C750[];
extern char lbl_1_data_1C754[];
extern char lbl_1_data_1C758[];
extern char lbl_1_data_1C75C[];
extern char lbl_1_data_1C760[];
extern char lbl_1_data_1C764[];
extern char lbl_1_data_1C768[];
extern char lbl_1_data_1C76C[];
extern char lbl_1_data_1C770[];
extern char lbl_1_data_1C774[];
extern char lbl_1_data_1C778[];
extern char lbl_1_data_1C77C[];
extern char lbl_1_data_1C780[];
extern char lbl_1_data_1C784[];
extern char lbl_1_data_1C788[];
extern char lbl_1_data_1C78C[];
extern char lbl_1_data_1C790[];
extern char lbl_1_data_1C794[];
extern char lbl_1_data_1C798[];
extern char lbl_1_data_1C79C[];
extern char lbl_1_data_1C7A0[];
extern char lbl_1_data_1C7A4[];
extern char lbl_1_data_1C7A8[];
extern char lbl_1_data_1C7AC[];
extern char lbl_1_data_1C7B0[];
extern char lbl_1_data_1C7B4[];
extern char lbl_1_data_1C7B8[];
extern char lbl_1_data_1C7BC[];
extern char lbl_1_data_1C7C0[];
extern char lbl_1_data_1C7C4[];
extern char lbl_1_data_1C7C8[];
extern char lbl_1_data_1C7CC[];
extern char lbl_1_data_1C7D0[];
extern char lbl_1_data_1C7D4[];
extern char lbl_1_data_1C7D8[];
extern char lbl_1_data_1C7DC[];
extern char lbl_1_data_1C7E0[];
extern char lbl_1_data_1C7E4[];
extern char lbl_1_data_1C7E8[];
extern char lbl_1_data_1C7EC[];
extern char lbl_1_data_1C7F0[];
extern char lbl_1_data_1C7F4[];
extern char lbl_1_data_1C7F8[];
extern char lbl_1_data_1C7FC[];
extern char lbl_1_data_1C800[];
extern char lbl_1_data_1C804[];
extern char lbl_1_data_1C808[];
extern char lbl_1_data_1C80C[];
extern char lbl_1_data_1C810[];
extern char lbl_1_data_1C814[];
extern char lbl_1_data_1C818[];
extern char lbl_1_data_1C81C[];
extern char lbl_1_data_1C820[];
extern char lbl_1_data_1C824[];
extern char lbl_1_data_1C828[];
extern char lbl_1_data_1C82C[];
extern char lbl_1_data_1C830[];
extern char lbl_1_data_1C834[];
extern char lbl_1_data_1C838[];
extern char lbl_1_data_1C83C[];
extern char lbl_1_data_1C840[];
extern char lbl_1_data_1C844[];
extern char lbl_1_data_1C848[];
extern char lbl_1_data_1C84C[];
extern char lbl_1_data_1C850[];
extern char lbl_1_data_1C854[];
extern char lbl_1_data_1C858[];
extern char lbl_1_data_1C85C[];
extern char lbl_1_data_1C860[];
extern char lbl_1_data_1C864[];
extern char lbl_1_data_1C868[];
extern char lbl_1_data_1C86C[];
extern char lbl_1_data_1C870[];
extern char lbl_1_data_1C874[];
extern char lbl_1_data_1C878[];
extern char lbl_1_data_1C87C[];
extern char lbl_1_data_1C880[];
extern char lbl_1_data_1C884[];
extern char lbl_1_data_1C888[];
extern char fn_1_52B68[];
extern char fn_1_52B8C[];
extern char fn_1_52BB0[];
extern char fn_1_52BD4[];
extern const PalRo_lbl_1_rodata_F88 lbl_1_rodata_F88;
extern const f32 lbl_1_rodata_FD0[60];
extern const PalRo_lbl_1_rodata_10C0 lbl_1_rodata_10C0;
extern const f32 lbl_1_rodata_10D4;
extern const f32 lbl_1_rodata_10D8;
extern const PalRo_lbl_1_rodata_10E0 lbl_1_rodata_10E0;
extern const PalRo_lbl_1_rodata_10F8 lbl_1_rodata_10F8;
extern const PalRo_lbl_1_rodata_295C lbl_1_rodata_295C;
extern const PalRo_lbl_1_rodata_26B8 lbl_1_rodata_26B8;
extern const PalRo_lbl_1_rodata_26F8 lbl_1_rodata_26F8;
extern const f32 lbl_1_rodata_2750;
extern const f32 lbl_1_rodata_2754;
extern const PalRo_lbl_1_rodata_2758 lbl_1_rodata_2758;
extern const f32 lbl_1_rodata_2A4C[2];
extern const f32 lbl_1_rodata_276C;
extern const f32 lbl_1_rodata_2770;
extern const f64 lbl_1_rodata_2778[2];
extern const PalRo_lbl_1_rodata_2788 lbl_1_rodata_2788;
extern const f32 lbl_1_rodata_27A0;
extern const f32 lbl_1_rodata_27A4[3];
extern const PalRo_lbl_1_rodata_2A98 lbl_1_rodata_2A98;
extern const PalRo_lbl_1_rodata_282C lbl_1_rodata_282C;
extern const f32 lbl_1_rodata_2868[2];
extern const f32 lbl_1_rodata_2870;
extern const f64 lbl_1_rodata_2878;
extern const PalRo_lbl_1_rodata_2B70 lbl_1_rodata_2B70;

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_F88 lbl_1_rodata_F88 __attribute__((aligned(8))) = {
    0x000000FFU,
    {0x7F, 0x7F, 0x7F, 0xFF},
    0x0000FFFFU,
    {0xFF, 0x00, 0x00, 0xFF, 0xFF, 0x7F, 0xFF, 0xFF, 0x7F, 0x00, 0x00, 0xFF, 0x7F, 0x3F, 0x7F, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0x7F, 0x7F, 0x7F, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
    {0x4FFF4FFFU, 0xAFFF4FFFU, 0x3F800000U, 0x3A83126FU, 0x3B03126FU, 0x4B800000U},
    4503599627370496.0
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_FD0[60] __attribute__((aligned(8))) = {
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    -1.0f, -1.0f, 1.0f, -1.0f,
    -1.0f, 1.0f, 1.0f, 1.0f,
    2.5999999f, 0.0f, 2.5999999f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    1.60000002f, -1.0f, 3.5999999f, -1.0f,
    -1.0f, 1.0f, 1.0f, 1.0f,
    -1.39999998f, 3.70000005f, 1.29999995f, 0.0f,
    1.60000002f, 0.5f, -0.899999976f, -0.800000012f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_10C0 lbl_1_rodata_10C0 __attribute__((aligned(8))) = {
    {0.0f, 0.0f},
    0.5,
    0.75f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_10D4 __attribute__((aligned(4))) = 1.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_10D8 __attribute__((aligned(8))) = 255.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_10E0 lbl_1_rodata_10E0 __attribute__((aligned(8))) = {
    4503599627370496.0,
    {0xFF, 0xFF, 0xFF, 0xFF},
    0x00000000U,
    2.046363295829523e-13
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_10F8 lbl_1_rodata_10F8 __attribute__((aligned(8))) = {
    4503601774854144.0,
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4DC,
    {0x07, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4E0,
    {0x08, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4E4,
    {0x01, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4E8,
    {0x01, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4EC,
    {0x02, 0x07, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4F0,
    {0x02, 0x07, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4F4,
    {0x08, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4F8,
    {0x08, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4FC,
    {0x10, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C500,
    {0x01, 0x08, 0x00, 0x00},
    (u8 *)&rgn_lbl_1_data_1C504,
    {0x0D, 0x0B, 0x00, 0x00},
    (u8 *)&rgn_lbl_1_data_1C508,
    {0x01, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C50C,
    {0x01, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C510,
    {0x0C, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C514,
    {0x06, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C518,
    {0x08, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C51C,
    {0x08, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C520,
    {0x03, 0x07, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C524,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C528,
    {0x02, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C52C,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C530,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C534,
    {0x03, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C538,
    {0x01, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C53C,
    {0x01, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C540,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C544,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C548,
    {0x01, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C54C,
    {0x01, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C550,
    {0x02, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C554,
    {0x01, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C558,
    {0x01, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C55C,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C560,
    {0x03, 0x07, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C564,
    {0x03, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C568,
    {0x02, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C56C,
    {0x01, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C570,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C574,
    {0x01, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C578,
    {0x02, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C57C,
    {0x02, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C580,
    {0x02, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C584,
    {0x01, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C588,
    {0x01, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C58C,
    {0x01, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C590,
    {0x01, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C594,
    {0x01, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C598,
    {0x01, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C59C,
    {0x01, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5A0,
    {0x01, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5A4,
    {0x02, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5A8,
    {0x02, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5AC,
    {0x02, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5B0,
    {0x02, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5B4,
    {0x01, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5B8,
    {0x01, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5BC,
    {0x01, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5C0,
    {0x01, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5C4,
    {0x01, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5C8,
    {0x02, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5CC,
    {0x02, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5D0,
    {0x02, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5D4,
    {0x02, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5D8,
    {0x02, 0x11, 0x00, 0x00},
    (u8 *)&rgn_lbl_1_data_1C5DC,
    {0x02, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5E0,
    {0x02, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5E4,
    {0x02, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5E8,
    {0x02, 0x10, 0x00, 0x00},
    (u8 *)&rgn_lbl_1_data_1C5EC,
    {0x02, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5F0,
    {0x02, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5F4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5F8,
    {0x02, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C5FC,
    {0x02, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C600,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C604,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C608,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C60C,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C610,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C614,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C618,
    {0x01, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C61C,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C620,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C624,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C628,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C62C,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C630,
    {0x01, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C634,
    {0x01, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C638,
    {0x01, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C63C,
    {0x01, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C640,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C644,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C648,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C64C,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&rgn_lbl_1_data_1C650,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C654,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C658,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C65C,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&rgn_lbl_1_data_1C660,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C664,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C668,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C66C,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&rgn_lbl_1_data_1C670,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C674,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C678,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C67C,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C680,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C684,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C688,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&rgn_lbl_1_data_1C68C,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C690,
    {0x07, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C694,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&rgn_lbl_1_data_1C698,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C69C,
    {0x09, 0x07, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6A0,
    {0x06, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6A4,
    {0x06, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6A8,
    {0x09, 0x07, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6AC,
    {0x03, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6B0,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6B4,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6B8,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6BC,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6C0,
    {0x07, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6C4,
    {0x05, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6C8,
    {0x07, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6CC,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6D0,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6D4,
    {0x02, 0x15, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6D8,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6DC,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6E0,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6E4,
    {0x04, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6E8,
    {0x05, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6EC,
    {0x04, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6F0,
    {0x04, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6F4,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6F8,
    {0x05, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C6FC,
    {0x04, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C700,
    {0x04, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C704,
    {0x09, 0x07, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C708,
    {0x05, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C70C,
    {0x05, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C710,
    {0x06, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C714,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C718,
    {0x04, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C71C,
    {0x04, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C720,
    {0x05, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C724,
    {0x04, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C728,
    {0x05, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C72C,
    {0x06, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C730,
    {0x06, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C734,
    {0x04, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C738,
    {0x05, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C73C,
    {0x01, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C740,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C744,
    {0x04, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C748,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C750,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C780,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C784,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C750,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C780,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C784,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C788,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C78C,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C790,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C794,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C798,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C79C,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A0,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A4,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A8,
    {0x04, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7AC,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B0,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B4,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B8,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7BC,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C0,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C4,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C8,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7CC,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D0,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D4,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D8,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7DC,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E0,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E4,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E8,
    {0x01, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7EC,
    {0x02, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C788,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C78C,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C790,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C794,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C798,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C79C,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A0,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A4,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A8,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7AC,
    {0x00, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B0,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B4,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B8,
    {0x00, 0x1D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7BC,
    {0x00, 0x15, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C0,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C4,
    {0x00, 0x15, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C8,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7CC,
    {0x00, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D0,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D4,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D8,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7DC,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E0,
    {0x00, 0x1F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E4,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E8,
    {0x00, 0x17, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7EC,
    {0x00, 0x13, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C788,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C78C,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C790,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C794,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C798,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C79C,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A0,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A4,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A8,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7AC,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B0,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B4,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B8,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7BC,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C0,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C4,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C8,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7CC,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D0,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D4,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D8,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7DC,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E0,
    {0x00, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E4,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E8,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7EC,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C750,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x00, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0x00, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C7F0,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F4,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F8,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7FC,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C750,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C800,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C804,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C808,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C80C,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C788,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C78C,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C790,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C794,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C798,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C79C,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A0,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A4,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A8,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7AC,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B0,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B4,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B8,
    {0x00, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7BC,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C0,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C4,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C8,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7CC,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D0,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D4,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D8,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7DC,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E0,
    {0x00, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E4,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E8,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7EC,
    {0x00, 0x0D, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C800,
    {0x00, 0x05, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C7F0,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F4,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F8,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7FC,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C750,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C800,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C804,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C808,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C80C,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C788,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C78C,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C790,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C794,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C798,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C79C,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A0,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A4,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A8,
    {0x00, 0x05, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7AC,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B0,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B4,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B8,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7BC,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C0,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C4,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C8,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7CC,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D0,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D4,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D8,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7DC,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E0,
    {0x00, 0x0B, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E4,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E8,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7EC,
    {0x00, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C750,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x00, 0x19, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0xFD, 0x07, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0xFD, 0x05, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C780,
    {0xFD, 0x09, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C750,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x00, 0x11, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0xFE, 0x05, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0xFE, 0x03, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C780,
    {0xFE, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C750,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x00, 0x1A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0xFD, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0xFD, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C780,
    {0xFD, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4E0,
    {0x00, 0x02, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C810,
    {0x00, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4DC,
    {0x00, 0x02, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C814,
    {0x00, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C818,
    {0x00, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F0,
    {0x00, 0x02, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F4,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F8,
    {0x00, 0x02, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7FC,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C750,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0x00, 0x02, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0x00, 0x02, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C800,
    {0x00, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C804,
    {0x00, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C808,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C80C,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C788,
    {0x00, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C78C,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C790,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C794,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C798,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C79C,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A0,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A4,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A8,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7AC,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B0,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B4,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B8,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7BC,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C0,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C4,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C8,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7CC,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D0,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D4,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D8,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7DC,
    {0x00, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E0,
    {0x00, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E4,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E8,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7EC,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C81C,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C820,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C824,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C828,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C82C,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C830,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C834,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C838,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C83C,
    {0x00, 0x02, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C840,
    {0x00, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C844,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C848,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C84C,
    {0x00, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C850,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C854,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C858,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C85C,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C860,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C864,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C868,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C86C,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C870,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C874,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C878,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C87C,
    {0x00, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C880,
    {0x00, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4E0,
    {0x0A, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C810,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4DC,
    {0x09, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C814,
    {0x08, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C818,
    {0x08, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F0,
    {0x09, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F4,
    {0x05, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F8,
    {0x0A, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7FC,
    {0x05, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C750,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x07, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x0A, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x0A, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x09, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x09, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x05, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C788,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C78C,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C790,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C794,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C798,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C79C,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A0,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A4,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A8,
    {0x07, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7AC,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B0,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B4,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B8,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7BC,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C0,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C4,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C8,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7CC,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D0,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D4,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D8,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7DC,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E0,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E4,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E8,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7EC,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C81C,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C820,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C824,
    {0x05, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C828,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C82C,
    {0x05, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C830,
    {0x05, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C834,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C838,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C83C,
    {0x08, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C840,
    {0x07, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C844,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C848,
    {0x08, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C84C,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C850,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C854,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C858,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C85C,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C860,
    {0x04, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C864,
    {0x06, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C868,
    {0x06, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C86C,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C870,
    {0x03, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C874,
    {0x01, 0x16, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C878,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C87C,
    {0x02, 0x14, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C880,
    {0x05, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x18, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4E0,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C810,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4DC,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C814,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C818,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C884,
    {0x03, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F0,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F4,
    {0x03, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F8,
    {0x00, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7FC,
    {0x05, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C750,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C800,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C804,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C808,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C80C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C788,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C78C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C790,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C794,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C798,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C79C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A8,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7AC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B8,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7BC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C8,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7CC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D8,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7DC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E8,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7EC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C81C,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C820,
    {0x04, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C824,
    {0x04, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C828,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C82C,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C830,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C834,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C838,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C83C,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C840,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C844,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C848,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C84C,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C850,
    {0x04, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C854,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C858,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C85C,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C860,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C864,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    0x00000000U,
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4E0,
    {0x07, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C888,
    {0x04, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C810,
    {0x01, 0x0F, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4DC,
    {0x06, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C814,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C818,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C884,
    {0x03, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F0,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F4,
    {0x03, 0x0C, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7F8,
    {0x00, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7FC,
    {0x05, 0x08, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C750,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C754,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C758,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C75C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C760,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C764,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C768,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C76C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C770,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C774,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C778,
    {0x07, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C77C,
    {0x07, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C800,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C804,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C808,
    {0x02, 0x0E, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C80C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C788,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C78C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C790,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C794,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C798,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C79C,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7A8,
    {0x06, 0x06, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7AC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7B8,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7BC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7C8,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7CC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7D8,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7DC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E0,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E4,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7E8,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C7EC,
    {0x01, 0x10, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C4D8,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C81C,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C820,
    {0x04, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C824,
    {0x04, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C828,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C82C,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C830,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C834,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C838,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C83C,
    {0x07, 0x04, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C840,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C844,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C848,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C84C,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C850,
    {0x04, 0x0A, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C854,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C858,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C85C,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C860,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C864,
    {0x00, 0x12, 0x00, 0x00},
    (u8 *)&lbl_1_data_1C74C,
    {0x00000000U, 0x00000000U, 0x3F000000U, 0x3C23D70AU, 0x3CA3D70AU, 0x3D23D70AU}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_295C lbl_1_rodata_295C __attribute__((aligned(4))) = {
    {-1.0f, 640.0f, 480.0f},
    {0x80, 0x80, 0x80, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x00},
    {0.0f, 320.0f, 150.0f, 12.0f, 2.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_26B8 lbl_1_rodata_26B8 __attribute__((aligned(4))) = {
    {0.100000001f, 0.0f, 0.0f, 13.0f, 26.0f, 0.188235298f, 0.800000012f, 4.0f, 8.0f, 6.0f, 16.0f},
    {0xFF, 0x00, 0xFF, 0xFF},
    {450.0f, 30.0f, 0.0900000036f, 0.0949999988f, 0.0f}
};
#pragma explicit_zero_data reset

#ifdef __MWERKS__
#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_26F8 lbl_1_rodata_26F8 __attribute__((aligned(8))) = {
    {0.0f, 0.0f, 0.0f, 0.100000001f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f},
    0x00000005U,
    0.0f,
    {0xFF, 0xFF, 0xFF, 0xFF},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}
};
#pragma explicit_zero_data reset
#endif

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_2750 __attribute__((aligned(8))) = 0.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_2754 __attribute__((aligned(4))) = 1.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_2758 lbl_1_rodata_2758 __attribute__((aligned(8))) = {
    4503599627370496.0,
    0x425C0000U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_2A4C[2] __attribute__((aligned(4))) = {
    0.100000001f, 90000.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_276C __attribute__((aligned(4))) = 480.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_2770 __attribute__((aligned(8))) = 640.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_2778[2] __attribute__((aligned(8))) = {
    4503601774854144.0, 0.5
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_2788 lbl_1_rodata_2788 __attribute__((aligned(8))) = {
    {0.75f, 0.0f},
    0.0024056260000000001,
    {320.0f, 240.0f}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_27A0 __attribute__((aligned(8))) = 255.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_27A4[3] __attribute__((aligned(4))) = {
    0.5f, 2.0f, 4.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_2A98 lbl_1_rodata_2A98 __attribute__((aligned(8))) = {
    {0x00, 0x00, 0x00, 0x00},
    {0x40000000U, 0x40000000U},
    {0x00, 0x00, 0x00, 0x00},
    {0x3F800000U, 0x3F800000U},
    {0x9B, 0x00, 0x00, 0x00},
    {0x40000000U, 0x40000000U},
    {0x9B, 0x00, 0x00, 0x00},
    {0x3F800000U, 0x3F800000U},
    {0x00, 0x00, 0xFF, 0x00},
    {0x40000000U, 0x40000000U},
    {0x00, 0x00, 0xFF, 0x00},
    {0x3F800000U, 0x3F800000U},
    {0xFF, 0xF2, 0x00, 0x00},
    {0x3F800000U, 0x3F800000U},
    {0xFF, 0x80, 0x00, 0x00},
    {0x3F800000U, 0x3F800000U},
    {0x00, 0x00, 0x80, 0x00},
    {0x40000000U, 0x40000000U},
    {0x00, 0x80, 0x00, 0x00},
    {0x3F800000U, 0x3F800000U},
    {(u8 *)&fn_1_52B68, (u8 *)&fn_1_52B8C, (u8 *)&fn_1_52BB0, (u8 *)&fn_1_52BD4}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_282C lbl_1_rodata_282C __attribute__((aligned(8))) = {
    0.125f,
    {0xFF, 0xFF, 0xFF, 0x00},
    {0.0f, 65536.0f, 80.0f, 60.0f},
    255.0,
    {8.0f, 13.0f, 26.0f, 0.00999999978f},
    0.00050000000000000001
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_2868[2] __attribute__((aligned(8))) = {
    20.0f, 0.0f
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_2870 __attribute__((aligned(8))) = 0.0f;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f64 lbl_1_rodata_2878 __attribute__((aligned(8))) = 4503601774854144.0;
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const PalRo_lbl_1_rodata_2B70 lbl_1_rodata_2B70 __attribute__((aligned(8))) = {
    {0.0f, 182.044449f, 0.5f, 0.0f, 1.875f, 0.0f, 3.60555553f},
    {0x20, 0x00, 0x00, 0x00},
    {1.75f, 0.0f}
};
#pragma explicit_zero_data reset

/* pal2c:host-text begin */
#ifndef __MWERKS__
/* PAL text (retail bytes) that no PAL source defines for the host and the pointer tables above name: host only, MWCC links the retail object. */
char lbl_1_data_1C4D8[2] __attribute__((aligned(8))) = " \000";
char lbl_1_data_1C4DC[2] __attribute__((aligned(4))) = "'\000";
char lbl_1_data_1C4E0[2] __attribute__((aligned(8))) = "!\000";
char lbl_1_data_1C4E4[4] __attribute__((aligned(4))) = "\201A\000\000";
char lbl_1_data_1C4E8[4] __attribute__((aligned(8))) = "\201B\000\000";
char lbl_1_data_1C4EC[4] __attribute__((aligned(4))) = "\201C\000\000";
char lbl_1_data_1C4F0[4] __attribute__((aligned(8))) = "\201D\000\000";
char lbl_1_data_1C4F4[4] __attribute__((aligned(4))) = "\201E\000\000";
char lbl_1_data_1C4F8[4] __attribute__((aligned(8))) = "\201L\000\000";
char lbl_1_data_1C4FC[4] __attribute__((aligned(4))) = "\201e\000\000";
char lbl_1_data_1C50C[4] __attribute__((aligned(4))) = "\201j\000\000";
char lbl_1_data_1C510[4] __attribute__((aligned(8))) = "\201i\000\000";
char lbl_1_data_1C514[4] __attribute__((aligned(4))) = "\201|\000\000";
char lbl_1_data_1C518[4] __attribute__((aligned(8))) = "\201I\000\000";
char lbl_1_data_1C51C[4] __attribute__((aligned(4))) = "\201F\000\000";
char lbl_1_data_1C520[4] __attribute__((aligned(8))) = "\241\000\000\000";
char lbl_1_data_1C524[4] __attribute__((aligned(4))) = "\242\000\000\000";
char lbl_1_data_1C528[4] __attribute__((aligned(8))) = "\243\000\000\000";
char lbl_1_data_1C52C[4] __attribute__((aligned(4))) = "\244\000\000\000";
char lbl_1_data_1C530[4] __attribute__((aligned(8))) = "\245\000\000\000";
char lbl_1_data_1C534[4] __attribute__((aligned(4))) = "\246\000\000\000";
char lbl_1_data_1C538[4] __attribute__((aligned(8))) = "\251\000\000\000";
char lbl_1_data_1C53C[4] __attribute__((aligned(4))) = "\252\000\000\000";
char lbl_1_data_1C540[4] __attribute__((aligned(8))) = "\253\000\000\000";
char lbl_1_data_1C544[4] __attribute__((aligned(4))) = "\254\000\000\000";
char lbl_1_data_1C548[4] __attribute__((aligned(8))) = "\255\000\000\000";
char lbl_1_data_1C54C[4] __attribute__((aligned(4))) = "\256\000\000\000";
char lbl_1_data_1C550[4] __attribute__((aligned(8))) = "\257\000\000\000";
char lbl_1_data_1C554[4] __attribute__((aligned(4))) = "\262\000\000\000";
char lbl_1_data_1C558[4] __attribute__((aligned(8))) = "\263\000\000\000";
char lbl_1_data_1C55C[4] __attribute__((aligned(4))) = "\265\000\000\000";
char lbl_1_data_1C560[4] __attribute__((aligned(8))) = "\267\000\000\000";
char lbl_1_data_1C564[4] __attribute__((aligned(4))) = "\270\000\000\000";
char lbl_1_data_1C568[4] __attribute__((aligned(8))) = "\271\000\000\000";
char lbl_1_data_1C56C[4] __attribute__((aligned(4))) = "\272\000\000\000";
char lbl_1_data_1C570[4] __attribute__((aligned(8))) = "\273\000\000\000";
char lbl_1_data_1C574[4] __attribute__((aligned(4))) = "\274\000\000\000";
char lbl_1_data_1C578[4] __attribute__((aligned(8))) = "\275\000\000\000";
char lbl_1_data_1C57C[4] __attribute__((aligned(4))) = "\276\000\000\000";
char lbl_1_data_1C580[4] __attribute__((aligned(8))) = "\277\000\000\000";
char lbl_1_data_1C584[4] __attribute__((aligned(4))) = "\300\000\000\000";
char lbl_1_data_1C588[4] __attribute__((aligned(8))) = "\301\000\000\000";
char lbl_1_data_1C58C[4] __attribute__((aligned(4))) = "\302\000\000\000";
char lbl_1_data_1C590[4] __attribute__((aligned(8))) = "\303\000\000\000";
char lbl_1_data_1C594[4] __attribute__((aligned(4))) = "\304\000\000\000";
char lbl_1_data_1C598[4] __attribute__((aligned(8))) = "\305\000\000\000";
char lbl_1_data_1C59C[4] __attribute__((aligned(4))) = "\306\000\000\000";
char lbl_1_data_1C5A0[4] __attribute__((aligned(8))) = "\307\000\000\000";
char lbl_1_data_1C5A4[4] __attribute__((aligned(4))) = "\310\000\000\000";
char lbl_1_data_1C5A8[4] __attribute__((aligned(8))) = "\311\000\000\000";
char lbl_1_data_1C5AC[4] __attribute__((aligned(4))) = "\312\000\000\000";
char lbl_1_data_1C5B0[4] __attribute__((aligned(8))) = "\313\000\000\000";
char lbl_1_data_1C5B4[4] __attribute__((aligned(4))) = "\314\000\000\000";
char lbl_1_data_1C5B8[4] __attribute__((aligned(8))) = "\315\000\000\000";
char lbl_1_data_1C5BC[4] __attribute__((aligned(4))) = "\316\000\000\000";
char lbl_1_data_1C5C0[4] __attribute__((aligned(8))) = "\317\000\000\000";
char lbl_1_data_1C5C4[4] __attribute__((aligned(4))) = "\320\000\000\000";
char lbl_1_data_1C5C8[4] __attribute__((aligned(8))) = "\321\000\000\000";
char lbl_1_data_1C5CC[4] __attribute__((aligned(4))) = "\322\000\000\000";
char lbl_1_data_1C5D0[4] __attribute__((aligned(8))) = "\323\000\000\000";
char lbl_1_data_1C5D4[4] __attribute__((aligned(4))) = "\324\000\000\000";
char lbl_1_data_1C5D8[4] __attribute__((aligned(8))) = "\325\000\000\000";
char lbl_1_data_1C5E0[4] __attribute__((aligned(8))) = "\330\000\000\000";
char lbl_1_data_1C5E4[4] __attribute__((aligned(4))) = "\331\000\000\000";
char lbl_1_data_1C5E8[4] __attribute__((aligned(8))) = "\332\000\000\000";
char lbl_1_data_1C5F0[4] __attribute__((aligned(8))) = "\334\000\000\000";
char lbl_1_data_1C5F4[4] __attribute__((aligned(4))) = "\335\000\000\000";
char lbl_1_data_1C5F8[4] __attribute__((aligned(8))) = "\336\000\000\000";
char lbl_1_data_1C5FC[4] __attribute__((aligned(4))) = "\337\000\000\000";
char lbl_1_data_1C600[4] __attribute__((aligned(8))) = "\340\000\000\000";
char lbl_1_data_1C604[4] __attribute__((aligned(4))) = "\341\000\000\000";
char lbl_1_data_1C608[4] __attribute__((aligned(8))) = "\342\000\000\000";
char lbl_1_data_1C60C[4] __attribute__((aligned(4))) = "\343\000\000\000";
char lbl_1_data_1C610[4] __attribute__((aligned(8))) = "\344\000\000\000";
char lbl_1_data_1C614[4] __attribute__((aligned(4))) = "\345\000\000\000";
char lbl_1_data_1C618[4] __attribute__((aligned(8))) = "\346\000\000\000";
char lbl_1_data_1C61C[4] __attribute__((aligned(4))) = "\347\000\000\000";
char lbl_1_data_1C620[4] __attribute__((aligned(8))) = "\350\000\000\000";
char lbl_1_data_1C624[4] __attribute__((aligned(4))) = "\351\000\000\000";
char lbl_1_data_1C628[4] __attribute__((aligned(8))) = "\352\000\000\000";
char lbl_1_data_1C62C[4] __attribute__((aligned(4))) = "\353\000\000\000";
char lbl_1_data_1C630[4] __attribute__((aligned(8))) = "\354\000\000\000";
char lbl_1_data_1C634[4] __attribute__((aligned(4))) = "\355\000\000\000";
char lbl_1_data_1C638[4] __attribute__((aligned(8))) = "\356\000\000\000";
char lbl_1_data_1C63C[4] __attribute__((aligned(4))) = "\357\000\000\000";
char lbl_1_data_1C640[4] __attribute__((aligned(8))) = "\360\000\000\000";
char lbl_1_data_1C644[4] __attribute__((aligned(4))) = "\361\000\000\000";
char lbl_1_data_1C648[4] __attribute__((aligned(8))) = "\362\000\000\000";
char lbl_1_data_1C64C[4] __attribute__((aligned(4))) = "\363\000\000\000";
char lbl_1_data_1C654[4] __attribute__((aligned(4))) = "\365\000\000\000";
char lbl_1_data_1C658[4] __attribute__((aligned(8))) = "\366\000\000\000";
char lbl_1_data_1C65C[4] __attribute__((aligned(4))) = "\370\000\000\000";
char lbl_1_data_1C664[4] __attribute__((aligned(4))) = "\372\000\000\000";
char lbl_1_data_1C668[4] __attribute__((aligned(8))) = "\373\000\000\000";
char lbl_1_data_1C66C[4] __attribute__((aligned(4))) = "\374\000\000\000";
char lbl_1_data_1C674[4] __attribute__((aligned(4))) = "\376\000\000\000";
char lbl_1_data_1C678[4] __attribute__((aligned(8))) = "\377\000\000\000";
char lbl_1_data_1C67C[4] __attribute__((aligned(4))) = "\202\201\000\000";
char lbl_1_data_1C680[4] __attribute__((aligned(8))) = "\202\202\000\000";
char lbl_1_data_1C684[4] __attribute__((aligned(4))) = "\202\203\000\000";
char lbl_1_data_1C688[4] __attribute__((aligned(8))) = "\202\204\000\000";
char lbl_1_data_1C690[4] __attribute__((aligned(8))) = "\202\206\000\000";
char lbl_1_data_1C694[4] __attribute__((aligned(4))) = "\202\207\000\000";
char lbl_1_data_1C69C[4] __attribute__((aligned(4))) = "\202\211\000\000";
char lbl_1_data_1C6A0[4] __attribute__((aligned(8))) = "\202\212\000\000";
char lbl_1_data_1C6A4[4] __attribute__((aligned(4))) = "\202\213\000\000";
char lbl_1_data_1C6A8[4] __attribute__((aligned(8))) = "\202\214\000\000";
char lbl_1_data_1C6AC[4] __attribute__((aligned(4))) = "\202\215\000\000";
char lbl_1_data_1C6B0[4] __attribute__((aligned(8))) = "\202\216\000\000";
char lbl_1_data_1C6B4[4] __attribute__((aligned(4))) = "\202\217\000\000";
char lbl_1_data_1C6B8[4] __attribute__((aligned(8))) = "\202\220\000\000";
char lbl_1_data_1C6BC[4] __attribute__((aligned(4))) = "\202\221\000\000";
char lbl_1_data_1C6C0[4] __attribute__((aligned(8))) = "\202\222\000\000";
char lbl_1_data_1C6C4[4] __attribute__((aligned(4))) = "\202\223\000\000";
char lbl_1_data_1C6C8[4] __attribute__((aligned(8))) = "\202\224\000\000";
char lbl_1_data_1C6CC[4] __attribute__((aligned(4))) = "\202\225\000\000";
char lbl_1_data_1C6D0[4] __attribute__((aligned(8))) = "\202\226\000\000";
char lbl_1_data_1C6D4[4] __attribute__((aligned(4))) = "\202\227\000\000";
char lbl_1_data_1C6D8[4] __attribute__((aligned(8))) = "\202\230\000\000";
char lbl_1_data_1C6DC[4] __attribute__((aligned(4))) = "\202\231\000\000";
char lbl_1_data_1C6E0[4] __attribute__((aligned(8))) = "\202\232\000\000";
char lbl_1_data_1C6E4[4] __attribute__((aligned(4))) = "\202`\000\000";
char lbl_1_data_1C6E8[4] __attribute__((aligned(8))) = "\202a\000\000";
char lbl_1_data_1C6EC[4] __attribute__((aligned(4))) = "\202b\000\000";
char lbl_1_data_1C6F0[4] __attribute__((aligned(8))) = "\202c\000\000";
char lbl_1_data_1C6F4[4] __attribute__((aligned(4))) = "\202d\000\000";
char lbl_1_data_1C6F8[4] __attribute__((aligned(8))) = "\202e\000\000";
char lbl_1_data_1C6FC[4] __attribute__((aligned(4))) = "\202f\000\000";
char lbl_1_data_1C700[4] __attribute__((aligned(8))) = "\202g\000\000";
char lbl_1_data_1C704[4] __attribute__((aligned(4))) = "\202h\000\000";
char lbl_1_data_1C708[4] __attribute__((aligned(8))) = "\202i\000\000";
char lbl_1_data_1C70C[4] __attribute__((aligned(4))) = "\202j\000\000";
char lbl_1_data_1C710[4] __attribute__((aligned(8))) = "\202k\000\000";
char lbl_1_data_1C714[4] __attribute__((aligned(4))) = "\202l\000\000";
char lbl_1_data_1C718[4] __attribute__((aligned(8))) = "\202m\000\000";
char lbl_1_data_1C71C[4] __attribute__((aligned(4))) = "\202n\000\000";
char lbl_1_data_1C720[4] __attribute__((aligned(8))) = "\202o\000\000";
char lbl_1_data_1C724[4] __attribute__((aligned(4))) = "\202p\000\000";
char lbl_1_data_1C728[4] __attribute__((aligned(8))) = "\202q\000\000";
char lbl_1_data_1C72C[4] __attribute__((aligned(4))) = "\202r\000\000";
char lbl_1_data_1C730[4] __attribute__((aligned(8))) = "\202s\000\000";
char lbl_1_data_1C734[4] __attribute__((aligned(4))) = "\202t\000\000";
char lbl_1_data_1C738[4] __attribute__((aligned(8))) = "\202u\000\000";
char lbl_1_data_1C73C[4] __attribute__((aligned(4))) = "\202v\000\000";
char lbl_1_data_1C740[4] __attribute__((aligned(8))) = "\202w\000\000";
char lbl_1_data_1C744[4] __attribute__((aligned(4))) = "\202x\000\000";
char lbl_1_data_1C748[4] __attribute__((aligned(8))) = "\202y\000\000";
char lbl_1_data_1C74C[4] __attribute__((aligned(4))) = {0};
char lbl_1_data_1C750[2] __attribute__((aligned(8))) = "0\000";
char lbl_1_data_1C754[2] __attribute__((aligned(4))) = "1\000";
char lbl_1_data_1C758[2] __attribute__((aligned(8))) = "2\000";
char lbl_1_data_1C75C[2] __attribute__((aligned(4))) = "3\000";
char lbl_1_data_1C760[2] __attribute__((aligned(8))) = "4\000";
char lbl_1_data_1C764[2] __attribute__((aligned(4))) = "5\000";
char lbl_1_data_1C768[2] __attribute__((aligned(8))) = "6\000";
char lbl_1_data_1C76C[2] __attribute__((aligned(4))) = "7\000";
char lbl_1_data_1C770[2] __attribute__((aligned(8))) = "8\000";
char lbl_1_data_1C774[2] __attribute__((aligned(4))) = "9\000";
char lbl_1_data_1C778[2] __attribute__((aligned(8))) = ":\000";
char lbl_1_data_1C77C[2] __attribute__((aligned(4))) = ";\000";
char lbl_1_data_1C780[2] __attribute__((aligned(8))) = "<\000";
char lbl_1_data_1C784[2] __attribute__((aligned(4))) = "=\000";
char lbl_1_data_1C788[2] __attribute__((aligned(8))) = "A\000";
char lbl_1_data_1C78C[2] __attribute__((aligned(4))) = "B\000";
char lbl_1_data_1C790[2] __attribute__((aligned(8))) = "C\000";
char lbl_1_data_1C794[2] __attribute__((aligned(4))) = "D\000";
char lbl_1_data_1C798[2] __attribute__((aligned(8))) = "E\000";
char lbl_1_data_1C79C[2] __attribute__((aligned(4))) = "F\000";
char lbl_1_data_1C7A0[2] __attribute__((aligned(8))) = "G\000";
char lbl_1_data_1C7A4[2] __attribute__((aligned(4))) = "H\000";
char lbl_1_data_1C7A8[2] __attribute__((aligned(8))) = "I\000";
char lbl_1_data_1C7AC[2] __attribute__((aligned(4))) = "J\000";
char lbl_1_data_1C7B0[2] __attribute__((aligned(8))) = "K\000";
char lbl_1_data_1C7B4[2] __attribute__((aligned(4))) = "L\000";
char lbl_1_data_1C7B8[2] __attribute__((aligned(8))) = "M\000";
char lbl_1_data_1C7BC[2] __attribute__((aligned(4))) = "N\000";
char lbl_1_data_1C7C0[2] __attribute__((aligned(8))) = "O\000";
char lbl_1_data_1C7C4[2] __attribute__((aligned(4))) = "P\000";
char lbl_1_data_1C7C8[2] __attribute__((aligned(8))) = "Q\000";
char lbl_1_data_1C7CC[2] __attribute__((aligned(4))) = "R\000";
char lbl_1_data_1C7D0[2] __attribute__((aligned(8))) = "S\000";
char lbl_1_data_1C7D4[2] __attribute__((aligned(4))) = "T\000";
char lbl_1_data_1C7D8[2] __attribute__((aligned(8))) = "U\000";
char lbl_1_data_1C7DC[2] __attribute__((aligned(4))) = "V\000";
char lbl_1_data_1C7E0[2] __attribute__((aligned(8))) = "W\000";
char lbl_1_data_1C7E4[2] __attribute__((aligned(4))) = "X\000";
char lbl_1_data_1C7E8[2] __attribute__((aligned(8))) = "Y\000";
char lbl_1_data_1C7EC[2] __attribute__((aligned(4))) = "Z\000";
char lbl_1_data_1C7F0[2] __attribute__((aligned(8))) = ",\000";
char lbl_1_data_1C7F4[2] __attribute__((aligned(4))) = "-\000";
char lbl_1_data_1C7F8[2] __attribute__((aligned(8))) = ".\000";
char lbl_1_data_1C7FC[2] __attribute__((aligned(4))) = "/\000";
char lbl_1_data_1C800[2] __attribute__((aligned(8))) = "[\000";
char lbl_1_data_1C804[2] __attribute__((aligned(4))) = "]\000";
char lbl_1_data_1C808[2] __attribute__((aligned(8))) = "_\000";
char lbl_1_data_1C80C[2] __attribute__((aligned(4))) = "\077\000";
char lbl_1_data_1C810[2] __attribute__((aligned(8))) = "&\000";
char lbl_1_data_1C814[2] __attribute__((aligned(4))) = "(\000";
char lbl_1_data_1C818[2] __attribute__((aligned(8))) = ")\000";
char lbl_1_data_1C81C[2] __attribute__((aligned(4))) = "a\000";
char lbl_1_data_1C820[2] __attribute__((aligned(8))) = "b\000";
char lbl_1_data_1C824[2] __attribute__((aligned(4))) = "c\000";
char lbl_1_data_1C828[2] __attribute__((aligned(8))) = "d\000";
char lbl_1_data_1C82C[2] __attribute__((aligned(4))) = "e\000";
char lbl_1_data_1C830[2] __attribute__((aligned(8))) = "f\000";
char lbl_1_data_1C834[2] __attribute__((aligned(4))) = "g\000";
char lbl_1_data_1C838[2] __attribute__((aligned(8))) = "h\000";
char lbl_1_data_1C83C[2] __attribute__((aligned(4))) = "i\000";
char lbl_1_data_1C840[2] __attribute__((aligned(8))) = "j\000";
char lbl_1_data_1C844[2] __attribute__((aligned(4))) = "k\000";
char lbl_1_data_1C848[2] __attribute__((aligned(8))) = "l\000";
char lbl_1_data_1C84C[2] __attribute__((aligned(4))) = "m\000";
char lbl_1_data_1C850[2] __attribute__((aligned(8))) = "n\000";
char lbl_1_data_1C854[2] __attribute__((aligned(4))) = "o\000";
char lbl_1_data_1C858[2] __attribute__((aligned(8))) = "p\000";
char lbl_1_data_1C85C[2] __attribute__((aligned(4))) = "q\000";
char lbl_1_data_1C860[2] __attribute__((aligned(8))) = "r\000";
char lbl_1_data_1C864[2] __attribute__((aligned(4))) = "s\000";
char lbl_1_data_1C868[2] __attribute__((aligned(8))) = "t\000";
char lbl_1_data_1C86C[2] __attribute__((aligned(4))) = "u\000";
char lbl_1_data_1C870[2] __attribute__((aligned(8))) = "v\000";
char lbl_1_data_1C874[2] __attribute__((aligned(4))) = "w\000";
char lbl_1_data_1C878[2] __attribute__((aligned(8))) = "x\000";
char lbl_1_data_1C87C[2] __attribute__((aligned(4))) = "y\000";
char lbl_1_data_1C880[2] __attribute__((aligned(8))) = "z\000";
char lbl_1_data_1C884[2] __attribute__((aligned(4))) = "+\000";
char lbl_1_data_1C888[2] __attribute__((aligned(8))) = "\042\000";
#endif
/* pal2c:host-text end */
