# TODO Node-RED - SmartPlant

Tai lieu tham chieu:
- Cau hinh hien tai: `node-red-mqtt/flows.json`
- Yeu cau proposal: `docs/3_24127137_24127543_PROPOSAL.pdf`
- Pham vi: bo sung cac flow theo F01-F08

## Tom tat hien trang

| ID | Chuc nang | Trang thai hien tai | Ket luan |
|---|---|---|---|
| F01 | Muc nuoc MQTT -> frontend | Mot phan | Co MQTT in `plant/+/tank`, gauge/text, nhung payload/topic va luong luu log chua ro rang |
| F02 | Dieu khien LED RGB qua backend/ESP32 | Mot phan | Co ui-button va MQTT out, nhung MQTT out chua co topic/payload |
| F03 | Tu dong bom theo nguong do am dat | Thieu | Chua thay MQTT do am dat, nguong, pump va cau H |
| F04 | Luu do am dat moi 1 gio | Thieu/Mot phan | Co INSERT `moisture_log`, nhung khong thay scheduler va input do am dat rieng |
| F05 | Line chart lich su do am dat | Mot phan | Co ui-chart, nhung chua thay SQL/format du lieu chart hoan chinh |
| F06 | Push notification khi thieu nuoc va sau tuoi | Thieu | Khong thay push service va trigger two-trang-thai |
| F07 | Email canh bao khi binh nuoc gan het | Mot phan/Thieu | Co dong nhan muc nuoc, nhung khong thay email node, nguong va debounce |
| F08 | Dang ky/dang nhap bang PostgreSQL | Mot phan | Co Log In/Sign Up va truy van user, can bo mat khau plaintext, session va scope |

Flow hien tai gom 5 tab: Log In, Sign Up, Home, Control, Statistic; co MQTT broker local, MQTT in `plant/+/tank`, MQTT out cho LED, cac node PostgreSQL va dashboard UI2.

## P0 - Hop dong du lieu va hien trang

- [ ] Chuan hoa MQTT topic va payload cho tat ca sensor/actuator.
  - [ ] Topic do am dat, muc nuoc, LED va pump trang thai.
  - [ ] Payload JSON hoac gia tri nguyen thuy, co cach parse duy nhat.
  - [ ] Quy tac trich xuat `userId` va validation gia tri ngoai pham vi.
- [ ] Chuyen broker host, port, database config va nguong sang bien moi truong/context.
- [ ] Chuyen nguong tuoi, nguong muc nuoc thap, chu ky 1 gio thanh cau hinh runtime.
- [ ] Xu ly MQTT reconnect, payload sai kieu va gia tri rong tren moi MQTT in.
- [ ] Go bo hoac tat cac debug tam khoi flow production.

## F01 - Doc muc nuoc va hien thi frontend

Trang thai: Mot phan.

Co hai MQTT in nhan `plant/+/tank`, mot gauge "Tank level" va cac text/dashboard lien quan.

- [x] Xac dinh unit va pham vi thuc te cua sensor muc nuoc voi firmware.
  - Firmware doc trung binh 8 mau ADC 12 bit tren GPIO35. ADC 200 tuong ung 0% (can), ADC 2400 tuong ung 100% (day); noi suy tuyen tinh va gioi han ket qua trong 0-100%. Day la moc trong code, chua xac minh tren binh that.
- [x] Tach thanh cac node: MQTT in -> parse/validate -> PostgreSQL -> dashboard.
- [x] Ghi muc nuoc vao bang `tank_log` voi dung `user_id`, gia tri va `created`.
- [ ] Loc du lieu theo nguoi dung dang dang nhap.
- [ ] Them xu ly gia tri loi, MQTT ngat va du lieu cu.
- [ ] Xac nhan ui gauge/text nhan dung gia tri 0-100 hoac mapping dung.
- **Phan cong:** Thao, 10 gio.
- **Nghiem thu:** Gui MQTT muc nuoc -> gauge/text thay doi -> mot dong `tank_log` dung du lieu duoc ghi.

## F02 - Dieu khien LED RGB 5V

Trang thai: Mot phan.

Co ui-button va MQTT out trong tab Control, nhung MQTT out hien tai khong co topic va khong thay payload hop dong ro rang.

- [ ] Dat topic MQTT cho LED, vi du `plant/{userId}/led/set`.
- [ ] Dinh nghia payload bat/tat hoac mau RGB va firmware xu ly dung payload.
- [ ] Tao Function truyen `topic`, `payload` va kiem tra session.
- [ ] Them topic phan hoi trang thai LED neu firmware ho tro.
- [ ] Cap nhat UI sang "Dang gui", "Thanh cong", "That bai" thay vi chot bat/tat vo hinh.
- [ ] Them timeout neu khong co phan hoi tu ESP32.
- **Phan cong:** Truc, 8 gio.
- **Nghiem thu:** Nhan nut frontend -> publish MQTT dung topic/payload -> LED bat/tat -> UI thay doi trang thai.

## F03 - Bom tu dong theo nguong do am dat

Trang thai: Thieu.

Chua thay MQTT input do am dat, Switch nguong, MQTT output pump va chan an toan.

- [ ] Them MQTT in cho topic do am dat rieng.
- [ ] Parse va kiem tra gia tri soil-moisture.
- [ ] Them Switch so sanh voi nguong tu dat cau hinh.
- [ ] Them MQTT out lenh pump ON/OFF va topic trang thai cau H.
- [ ] Them debounce va thoi gian pump toi thieu/toi da.
- [ ] Tam khoa pump khi muc nuoc thap, sensor loi hoac MQTT ngat.
- [ ] Chi gui pump OFF sau khi den nguong hoac timeout.
- **Phan cong:** Thao, 12 gio.
- **Nghiem thu:** Do am duoi nguong -> pump ON -> sau nguong/timeout -> pump OFF; khong lap lenh lien tuc.

## F04 - Luu do am dat moi 1 gio len Supabase

Trang thai: Thieu/Mot phan.

Co INSERT vao `public.moisture_log (user_id, moist)`, nhung khong thay MQTT do am dat rieng hoac scheduler 1 gio; flow nay co the dang nham payload muc nuoc voi cot do am.

- [ ] Them MQTT in do am dat rieng va tach khoi flow muc nuoc.
- [ ] Sua/cache gia tri `moist` theo dong input dung.
- [ ] Them Inject/Scheduler chay moi 1 gio hoac trigger co gio dong bo.
- [ ] Ghi dung mot dong moi gio cho moi user.
- [ ] Xac minh schema: `moisture_log(user_id, moist, created)`.
- [ ] Tranh ghi trung lap neu flow reconnect hoac restart.
- [ ] Them retry va log loi DB co bo loc user.
- **Phan cong:** Truc, 8 gio.
- **Nghiem thu:** Sau 2-3 chu ky/giai lap, moi gio co dung mot ban ghi do am dat voi timestamp va `user_id` dung.

## F05 - Line chart lich su do am dat

Trang thai: Mot phan.

Co ui-chart tren tab Statistic, nhung chua thay luong SQL/Function truyen du lieu moi cho chart va loc theo user.

- [ ] SQL lay lich su `moisture_log` theo `user_id` va khoang thoi gian.
- [ ] Sap xep theo `created ASC`.
- [ ] Them Function chuyen ket qua thanh format line chart cua Dashboard/UI2 dang dung.
- [ ] Chi load sau khi co session va bo inject du lieu demo neu can.
- [ ] Them refresh khi vao tab Statistic va theo chu ky hop ly.
- [ ] Them filter khoang thoi gian neu UI yeu cau.
- **Phan cong:** Truc, 8 gio.
- **Nghiem thu:** Dang nhap -> mo Statistic -> line chart hien lich su theo thoi gian va dung nguoi dung.

## F06 - Push notification cho hai trang thai tuoi

Trang thai: Thieu.

Khong thay notification service va trigger hai thong diep cho thieu nuoc/tuoi thanh cong.

- [ ] Chon dich vu push/PWA/firebase hoac phuong an Node-RED da duoc du an chap nhan.
- [ ] Gui "Cây đang thiếu nước" khi do am duoi nguong.
- [ ] Gui "Tưới nước thành công" khi pump hoan tat va do am dat dat nguong.
- [ ] Them debounce/de-duplicate neu do am van thap qua nhieu chu ky.
- [ ] Luu trang thai lan cuoi theo user de tranh gui lap.
- [ ] Xu ly loi push va khong lam dung flow sensor/pump.
- **Phan cong:** Truc, 10 gio.
- **Nghiem thu:** Duoi nguong gui mot lan thong bao thieu nuoc; sau pump hoan tat gui thong bao thanh cong; khong gui lap lai lien tuc.

## F07 - Email canh bao muc nuoc thap

Trang thai: Mot phan/Thieu.

Co dau nhan muc nuoc, nhung khong thay Gmail/SMTP node, nguong va debounce.

- [ ] Kiem tra/cai `node-red-node-email` neu dung SMTP/Gmail.
- [ ] Them function lay email cua user dang dang nhap.
- [ ] Them Switch khi muc nuoc duoi nguong va lock canh bao.
- [ ] Gui email kem gia tri, thoi gian va thong tin thiet bi.
- [ ] Chi gui lai sau khi muc nuoc tro lai binh thuong va duoi nguong mot lan nua.
- [ ] Cau hinh SMTP/Gmail credential qua secret, khong ghi trong flow export.
- [ ] Them xu ly loi SMTP va debug an toan.
- **Phan cong:** Thao, 6 gio.
- **Nghiem thu:** Muc nuoc thap -> mot email den Gmail dung user; khong gui spam trong debounce.

## F08 - Dang ky/dang nhap va luu user

Trang thai: Mot phan.

Co Log In, Sign Up, truy van PostgreSQL va luu `currentUserId` vao global context.

- [ ] Hash password thay vi luu password plaintext.
- [ ] Kiem tra payload rong, sai type va loi SQL ro rang.
- [ ] Thay global chung bang session/user scope de cac user khong nhan du lieu cheo.
- [ ] Them dang xuat va xoa session/user context.
- [ ] Bao ve dashboard va flow HTTP neu duoc expose ra internet.
- [ ] Kiem tra duplicate email va thong bao loi dang ky/dang nhap.
- [ ] Can lam sach secret va credential trong file export/backup neu da ton tai.
- [ ] Schema toi thieu: `user_data(id, email, password_hash, ...)`.
- **Phan cong:** Thao, 10 gio.
- **Nghiem thu:** Sign up dung mot lan, login dung vao Home, sai thong tin khong vao, logout xoa session va du lieu duoc loc theo user.

## Du lieu va bao mat

- [ ] Tao migration cho `user_data`, `moisture_log`, `tank_log` va bang trang thai pump neu can.
- [ ] Them foreign key `user_id -> user_data.id`.
- [ ] Them index theo `(user_id, created)`.
- [ ] Toi thieu quyen database credential cua Node-RED.
- [ ] Rotating credential neu DB/MQTT/Gmail credential da tung xuat hien trong Git hoac export.
- [ ] Khong commit `flows_cred.json`, `.config.*`, backup va secret sau khi hoan tat.

## Thu tu lam viec de xuat

1. F01 va hop dong MQTT muc nuoc.
2. F08 va session/user scope.
3. F02 MQTT LED.
4. F03 bom theo nguong.
5. F04 scheduler luu do am.
6. F05 chart lich su.
7. F07 email muc nuoc thap.
8. F06 push notification.

## Nghiệm thu cuoi

- [ ] Import `flows.json` tren Node-RED sach va deploy thanh cong.
- [ ] Kiem tra broker MQTT va reconnect.
- [ ] Test tung F01-F08 bang ESP32 va du lieu giai lap.
- [ ] Doi chieu topic/payload giua firmware, Node-RED va proposal.
- [ ] Kiem tra khong co prompt/login leak, log secret hoac payload khong hop le.
- [ ] Xoa debug tam va backup/rut secret khoi file JSON truoc khi commit.
