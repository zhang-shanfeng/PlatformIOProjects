# 项目介绍

基于 03_rtc_time 项目修改，核心是 WiFiManager 库管理 Wifi 密码的配置和连接，首次上电时没有 WiFi 密码，这是该库会创建一个Wifi 热点，我们用手机连上这个热点，然后会出来一个 Wifi 配置页面，选择我们正常使用的WiFi，输入密码即可。这样该库就有自动连上并报错这个Wifi的命名。下次上电时会自动使用保存的密码。

特质：
- AceButton
- U8G2 (SSD1306 OLED)
- 拆分为多文件
- RTC 时间显示
- 用 WiFiManager 库来管理 Wifi，Wifi 密码不用写入程序源码中，可用通过手机配置
- ADS1115 + A1308KUA-1-T
