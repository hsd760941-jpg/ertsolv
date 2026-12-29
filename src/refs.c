#include "refs.h"

static const char * const g_mohs_lines[] = {
    "# مقياس موهس للقساوة (1 - 10)",
    "1  - التلك (الأقل قساوة)",
    "2  - الجبس",
    "3  - الكالسيت",
    "4  - الفلوريت",
    "5  - الأباتيت",
    "6  - الأورثوكليز",
    "7  - الكوارتز",
    "8  - التوباز",
    "9  - الكوراندوم",
    "10 - الألماس (الأعلى قساوة)",
    "# اختبار الظفر والمسمار",
    "- الظفر (قساوة 2.5):",
    "  يخدش الجبس (2) ولا يخدش الكالسيت (3)",
    "- المسمار (~4.5):",
    "  إذا خدش المعدن: القساوة 1 - 4",
    "  إذا لم يخدش المعدن: القساوة 5 - 10"
};

static const char * const g_mohs_lines_en[] = {
    "# Mohs Hardness Scale (1 - 10)",
    "1  - Talc (softest)",
    "2  - Gypsum",
    "3  - Calcite",
    "4  - Fluorite",
    "5  - Apatite",
    "6  - Orthoclase",
    "7  - Quartz",
    "8  - Topaz",
    "9  - Corundum",
    "10 - Diamond (hardest)",
    "# Fingernail & Iron Nail Tests",
    "- Fingernail (H = 2.5):",
    "  Scratches gypsum (2), not calcite (3)",
    "- Iron Nail (~4.5):",
    "  If it scratches: hardness 1 - 4",
    "  If not scratched: hardness 5 - 10"
};

static const char * const g_orbits_lines[] = {
    "# المدارات الأربعة للأقمار",
    "- المنخفض: أقل من 2000km",
    "  الزمن: 90m (تصوير واستشعار)",
    "- المتوسط: 2000-35000km",
    "  الزمن: 12h (ملاحة GPS)",
    "- الثابت: 35786km",
    "  الاستخدام: طقس واتصالات",
    "- القطبي: يمر بالقطبين لمسح الأرض",
    "# أنواع البراكين الثلاثة",
    "- الدرعي: ضخم، ثوران هادئ",
    "  مثال: حرة رهاط",
    "- المخروطي: صغير، ثوران عنيف",
    "  مثال: حرة العيص",
    "- المركب: متوسط، الأخطر",
    "  مثال: جبل القدر بخيبر"
};

static const char * const g_orbits_lines_en[] = {
    "# Four Satellite Orbits",
    "- LEO: below 2000km",
    "  Period: 90m (imaging / sensing)",
    "- MEO: 2000-35000km",
    "  Period: 12h (GPS navigation)",
    "- GEO: 35786km",
    "  Use: weather & communications",
    "- Polar: passes poles to scan Earth",
    "# Three Volcano Types",
    "- Shield: huge, quiet eruption",
    "  Ex: Harrat Rahat",
    "- Cinder Cone: small, violent",
    "  Ex: Harrat Al-Ays",
    "- Composite: medium, most dangerous",
    "  Ex: Jabal Al-Qidr (Khaybar)"
};

static const ErtRef g_refs[ERT_REF_COUNT] = {
    { "MOHS", "مقياس موهس والظفر/المسمار", "Mohs Scale & Nail Tests",
      g_mohs_lines, g_mohs_lines_en,
      (int)(sizeof(g_mohs_lines) / sizeof(g_mohs_lines[0])) },
    { "REF2", "المدارات الأربعة والبراكين", "Orbits & Volcano Types",
      g_orbits_lines, g_orbits_lines_en,
      (int)(sizeof(g_orbits_lines) / sizeof(g_orbits_lines[0])) }
};

const ErtRef *ert_get_ref(int idx)
{
    if (idx < 0 || idx >= ERT_REF_COUNT) return &g_refs[0];
    return &g_refs[idx];
}
