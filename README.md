# WristChromium v0.1
Wear OS için deneysel açık kaynak Chromium yaması. Google Chrome'un kapalı kaynak bileşenlerini içermez; Blink/V8 motorunu kullanan gerçek Chromium Android tarayıcısına saat arayüzü ekler. APK henüz derlenmemiş ve cihazda test edilmemiştir.

## Derleme
Resmi kılavuz: https://chromium.googlesource.com/chromium/src/+/main/docs/android_build_instructions.md
Linux x64, depot_tools, Chromium Android checkout, bağımlılıklar ve gclient runhooks gerekir. En az 100 GB boş disk, tercihen daha fazla ve 16 GB üzeri RAM önerilir.
```sh
python3 -m unittest discover -s tests -v
python3 patch.py /path/to/chromium/src --dry-run
bash build.sh /path/to/chromium/src arm64
```
Çıktı: Chromium src/out/Wrist-arm64/apks/ChromePublic.apk (isim sürüme bağlı olabilir). Wear OS ABI kontrolü: adb shell getprop ro.product.cpu.abilist. Yalnız 32 bit ARM varsa arm seçin. Kurulum için Chromium'un kendi install sarmalayıcısı veya tek APK için adb install -r kullanılabilir.

## GitHub Actions
Yama birim testleri standart runner üzerinde çalışabilir. Tam Chromium derlemesi standart ücretsiz runner disk kapasitesini aşar. APK iş akışı için özel, güvenilir, yeterli diskli Linux x64 runner ve hazırlanmış Chromium checkout gerekir; public depoya self-hosted runner bağlamayın. Önce depoyu private yapın. Google hesap senkronizasyonu, ilk açılış, klavye, yuvarlak ekran uyumu ve cihazda çalışma doğrulanmamıştır. Hassas hesaplar için kullanmayın.
