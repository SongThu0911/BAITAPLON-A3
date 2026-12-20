đề bài yêu cầu xây dựng một chương trình quản lý dự án phần mềm.
Có 2 nhóm lớp chính: Lớp công việc và lớp nhân sự.
A: NHÓM LỚP CÔNG VIỆC
1. CongViec
Đây là lớp cơ sở, chứa những thông tin chung của một công việc:
- Mã công việc.
- Tên công việc.
- Số ngày.
- Người phụ trách.
- Phần trăm hoàn thành.
Lớp này có các hàm ảo:
- tienDo(): tính tiến độ.
- chiPhi(): tính chi phí.
- soNgay(): lấy số ngày.
2. CongViecDon
Là công việc đơn, không chứa công việc con.
Ví dụ: Công việc thiết kế logo mất 3 ngày, hoàn thành 50%.
3. CongViecLapTrinh
Là công việc lập trình, kế thừa từ CongViecDon.
Ví dụ: Lập trình chức năng đăng nhập.
4. CongViecKiemThu
Là công việc kiểm thử, kế thừa từ CongViecLapTrinh theo đúng sơ đồ đề bài.
Ví dụ: Kiểm thử chức năng đăng nhập.
5. NhomCongViec
Đây là một nhóm công việc, có thể chứa:
- Công việc đơn.
- Công việc lập trình.
- Công việc kiểm thử.
- Nhóm công việc khác.
Ví dụ: Nhóm lập trình chứa nhóm lập trình giao diện và nhóm lập trình chức năng.
B: NHÓM LỚP NHÂN SỰ
--> Nhân sự-Lập trình viên-Lập trình viên trưởng 
+ LỚP DỰ ÁN -> lớp quản lý toàn bộ dự án
+ LỚP BÁO CÁO
--> Lớp này có nhiệm vụ tổng hợp thông tin và đưa ra báo cáo.
+ Lớp CongViecFactory -->Đây là lớp chuyên tạo công việc.
