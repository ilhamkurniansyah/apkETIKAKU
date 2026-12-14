#include "data.h"

#include "theme.h"

namespace {

Category makeCategory(const QString &key, const QString &name, const QString &note,
                      const QColor &tint, const QColor &text)
{
    Category c;
    c.key = key;
    c.name = name;
    c.note = note;
    c.tint = tint;
    c.text = text;
    return c;
}

LessonSection paragraph(const QString &heading, const QString &body)
{
    LessonSection s;
    s.kind = LessonSection::Paragraph;
    s.heading = heading;
    s.body = body;
    return s;
}

LessonSection callout(const QString &caption, const QString &heading, const QString &body)
{
    LessonSection s;
    s.kind = LessonSection::Callout;
    s.caption = caption;
    s.heading = heading;
    s.body = body;
    return s;
}

LessonSection numbered(const QString &heading, const QStringList &items)
{
    LessonSection s;
    s.kind = LessonSection::Numbered;
    s.heading = heading;
    s.bullets = items;
    return s;
}

}  // namespace

namespace Data {

const QVector<Category> &categories()
{
    static const QVector<Category> list = {
        makeCategory("sosial", "Etika Sosial", "Sopan santun yang terasa tulus.",
                     QColor(0xE8, 0xF7, 0xEF), QColor(0x0F, 0x7A, 0x5C)),
        makeCategory("digital", "Etika Digital", "Jejak yang kamu tinggalkan di layar.",
                     QColor(0xEC, 0xEF, 0xFB), QColor(0x3B, 0x4C, 0xA8)),
        makeCategory("akademik", "Etika Akademik", "Belajar jujur, tumbuh sungguhan.",
                     QColor(0xFD, 0xEE, 0xDE), QColor(0xC2, 0x6A, 0x1C)),
        makeCategory("fasilitas", "Fasilitas Umum", "Ruang yang kita pakai bersama.",
                     QColor(0xF1, 0xEC, 0xFB), QColor(0x6D, 0x4E, 0xA8)),
        makeCategory("berkendara", "Berkendara", "Tertib di jalan, selamat bersama.",
                     QColor(0xFD, 0xEC, 0xEF), QColor(0xB4, 0x42, 0x59)),
        makeCategory("lingkungan", "Lingkungan", "Kebiasaan kecil yang tinggal lama.",
                     QColor(0xE7, 0xF6, 0xF7), QColor(0x11, 0x77, 0x7C)),
    };
    return list;
}

const QVector<Lesson> &lessons()
{
    static const QVector<Lesson> list = [] {
        QVector<Lesson> v;

        {
            Lesson l;
            l.slug = "tepat-waktu";
            l.category = "akademik";
            l.eyebrow = "Etika Akademik";
            l.title = "Tepat Waktu, Bentuk Menghargai";
            l.summary = "Belajar menghargai waktu dari diri sendiri, dosen, dan teman di kelas.";
            l.minutes = 5;
            l.progress = 60;
            l.totalSections = 5;
            l.sections = {
                paragraph(QStringLiteral("Apa itu kedisiplinan?"),
                          QStringLiteral("Kedisiplinan adalah kesediaan untuk menaati aturan dan "
                                         "komitmen secara konsisten, bahkan saat tidak ada yang "
                                         "mengawasi. Di lingkungan kampus, sikap ini terlihat dari "
                                         "kebiasaan datang tepat waktu saat perkuliahan.")),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Perkuliahan dimulai pukul 08.00. Dinda memperkirakan "
                                       "perjalanan membutuhkan 30 menit. Ia berangkat pukul 07.15 "
                                       "agar punya waktu untuk menyiapkan diri sebelum kelas "
                                       "dimulai.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Pilihan kecil, dampak berbeda");
                    s.caption = QStringLiteral("Perilaku baik");
                    s.bullets = {
                        QStringLiteral("Berangkat lebih awal dan tiba sebelum kelas dimulai."),
                        QStringLiteral("Menyiapkan catatan dan fokus saat dosen mengajar."),
                        QStringLiteral("Memberi kabar jika ada kendala yang tidak terduga."),
                    };
                    return s;
                }(),
                callout(QStringLiteral("Kebiasaan tepat waktu membangun kepercayaan."),
                        QStringLiteral("Dampaknya untuk kita"),
                        QStringLiteral("Kamu lebih siap belajar, kelas berjalan tanpa gangguan, "
                                       "dan dosen serta teman merasa dihargai. Sebaliknya, "
                                       "keterlambatan berulang bisa mengganggu konsentrasi dan "
                                       "mengurangi kepercayaan orang lain.")),
                numbered(QStringLiteral("Mulai praktikkan hari ini"),
                         {QStringLiteral("Siapkan keperluan kuliah sejak malam sebelumnya."),
                          QStringLiteral("Pasang pengingat dan sediakan waktu cadangan."),
                          QStringLiteral("Tiba 10–15 menit lebih awal dari jadwal.")}),
            };
            l.takeawayTitle = QStringLiteral("Kedisiplinan");
            l.takeawayBody = QStringLiteral("Menghargai waktu adalah cara sederhana menghargai "
                                            "sesama.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = "pikir-dulu";
            l.category = "digital";
            l.eyebrow = "Etika Digital";
            l.title = "Pikir Dulu Sebelum Berbagi";
            l.summary = "Jaga privasi dan jangan sebarkan video orang lain tanpa izin.";
            l.minutes = 6;
            l.progress = 0;
            l.totalSections = 4;
            l.sections = {
                paragraph(QStringLiteral("Jejak yang tidak bisa ditarik kembali"),
                          QStringLiteral("Sekali tombol bagikan ditekan, isi layar berpindah ke "
                                         "tangan orang lain. Tangkapan layar, rekaman, dan unggahan "
                                         "bisa bertahan jauh lebih lama daripada niat awal kita "
                                         "mengirimnya.")),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Rekaman perkelahian di kantin beredar di grup kelas. Kamu "
                                       "mendapatkannya dan diminta ikut menyebarkan agar semua tahu. "
                                       "Orang di dalam rekaman itu bisa dikenali dari seragamnya.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Dua arah yang berbeda");
                    s.caption = QStringLiteral("Lebih aman");
                    s.bullets = {
                        QStringLiteral("Tanya dulu apakah orang di dalamnya setuju dibagikan."),
                        QStringLiteral("Hapus nama, wajah, dan lokasi bila tidak diperlukan."),
                        QStringLiteral("Laporkan ke pihak kampus bila isinya membahayakan."),
                    };
                    return s;
                }(),
                numbered(QStringLiteral("Kebiasaan yang bisa kamu mulai"),
                         {QStringLiteral("Berhenti tiga detik sebelum menekan bagikan."),
                          QStringLiteral("Minta izin sebelum mengunggah foto yang memuat orang lain."),
                          QStringLiteral("Ingat bahwa yang kamu kirim ke grup tidak berhenti di grup.")}),
            };
            l.takeawayTitle = QStringLiteral("Empati digital");
            l.takeawayBody = QStringLiteral("Privasi orang lain sama pentingnya dengan privasi "
                                            "kamu sendiri.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = "sopan-siapa-saja";
            l.category = "sosial";
            l.eyebrow = "Etika Sosial";
            l.title = "Sopan kepada Siapa Saja";
            l.summary = "Mulai dari cara menyapa hingga menghargai petugas kebersihan.";
            l.minutes = 4;
            l.progress = 100;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Sopan bukan soal siapa yang melihat"),
                          QStringLiteral("Etika sosial yang sehat tidak bergantung pada jabatan "
                                         "atau kehadiran orang penting. Cara kita memperlakukan "
                                         "petugas kebersihan, satpam, dan rekan kerja menunjukkan "
                                         "seberapa tulus sopan santun yang kita bawa.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Yang bisa dilakukan hari ini");
                    s.caption = QStringLiteral("Praktik langsung");
                    s.bullets = {
                        QStringLiteral("Menyapa dengan nama saat tahu namanya."),
                        QStringLiteral("Mengucapkan terima kasih setelah dibantu."),
                        QStringLiteral("Meminta izin sebelum mengambil keputusan yang menyangkut orang lain."),
                    };
                    return s;
                }(),
                numbered(QStringLiteral("Tiga hal yang perlu dihindari"),
                         {QStringLiteral("Memotong pembicaraan sebelum orang selesai."),
                          QStringLiteral("Memakai nada merendahkan saat meminta sesuatu."),
                          QStringLiteral("Membiarkan orang lain menunggu tanpa kabar.")}),
            };
            l.takeawayTitle = QStringLiteral("Penghargaan");
            l.takeawayBody = QStringLiteral("Setiap orang berhak diperlakukan dengan hormat, "
                                            "tanpa melihat perannya.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = "antre-menghargai";
            l.category = "fasilitas";
            l.eyebrow = "Fasilitas Umum";
            l.title = "Antre Itu Menghargai";
            l.summary = "Menghormati hak orang lain, meski sedang terburu-buru.";
            l.minutes = 4;
            l.progress = 0;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Antrean adalah kesepakatan"),
                          QStringLiteral("Saat semua orang menerima urutan yang sama, layanan "
                                         "berjalan lebih cepat untuk semua. Menyerobot antrean "
                                         "memindahkan waktu tunggu ke orang lain tanpa mereka pilih.")),
                callout(QStringLiteral("Contoh di kantin kampus"), QString(),
                        QStringLiteral("Kamu terlambat ke kelas berikutnya dan melihat antrean "
                                       "panjang. Temanmu di depan melambai agar kamu menyalip. "
                                       "Kelasmu bisa tertolong, tapi lima orang di belakang harus "
                                       "menunggu lebih lama.")),
                numbered(QStringLiteral("Cara menjaga antrean tetap adil"),
                         {QStringLiteral("Datang lebih awal bila waktu makan terbatas."),
                          QStringLiteral("Tanyakan dulu bila benar-benar perlu didahulukan."),
                          QStringLiteral("Tegur pelanggaran dengan cara yang sopan.")}),
            };
            l.takeawayTitle = QStringLiteral("Keadilan");
            l.takeawayBody = QStringLiteral("Waktu orang lain sama berharganya dengan waktu kamu.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = "tertib-jalan";
            l.category = "berkendara";
            l.eyebrow = QStringLiteral("Berkendara");
            l.title = QStringLiteral("Tertib di Jalan, Aman Bersama");
            l.summary = QStringLiteral("Kenali cara berbagi ruang jalan dengan sesama pengguna.");
            l.minutes = 6;
            l.progress = 0;
            l.totalSections = 4;
            l.sections = {
                paragraph(QStringLiteral("Jalan milik semua"),
                          QStringLiteral("Pengendara motor, pejalan kaki, dan sepeda berbagi "
                                         "ruang yang sama. Aturan lalu lintas dibuat agar "
                                         "perbedaan kecepatan dan ukuran kendaraan tidak berubah "
                                         "menjadi kecelakaan.")),
                callout(QStringLiteral("Kebiasaan yang sering terlewat"), QString(),
                        QStringLiteral("Menyalakan lampu sein sebelum berbelok, memberi ruang "
                                       "pada pesepeda, dan berhenti di belakang zebra cross adalah "
                                       "tiga hal kecil yang paling sering mencegah kecelakaan.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Negative;
                    s.heading = QStringLiteral("Kebiasaan yang perlu dihentikan");
                    s.caption = QStringLiteral("Berisiko");
                    s.bullets = {
                        QStringLiteral("Menerobos lampu merah karena jalan terlihat sepi."),
                        QStringLiteral("Berkendara sambil menatap ponsel."),
                        QStringLiteral("Berkendara melawan arah di jalan satu jalur."),
                    };
                    return s;
                }(),
                numbered(QStringLiteral("Periksa sebelum berkendara"),
                         {QStringLiteral("Rem, lampu, dan tekanan angin ban."),
                          QStringLiteral("Helm berstandar dan terpasang benar."),
                          QStringLiteral("Rute yang tidak memaksa kamu mengejar waktu.")}),
            };
            l.takeawayTitle = QStringLiteral("Keselamatan");
            l.takeawayBody = QStringLiteral("Tertib bukan lambat, tapi cara sampai dengan utuh.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = "peduli-bumi";
            l.category = "lingkungan";
            l.eyebrow = QStringLiteral("Lingkungan");
            l.title = QStringLiteral("Peduli Bumi dari Hal Kecil");
            l.summary = QStringLiteral("Tanggung jawab kita untuk tempat yang kita tinggali.");
            l.minutes = 5;
            l.progress = 0;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Dampak yang menumpuk"),
                          QStringLiteral("Satu botol plastik yang dibuang sembarangan tidak "
                                         "terlihat besar. Namun kebiasaan yang diulang ribuan orang "
                                         "setiap hari mengubah wajah lingkungan kampus dan kota.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Kebiasaan kecil yang berdampak");
                    s.caption = QStringLiteral("Bisa dimulai hari ini");
                    s.bullets = {
                        QStringLiteral("Membawa tumbler dan kotak makan sendiri."),
                        QStringLiteral("Memisahkan sampah organik dan plastik."),
                        QStringLiteral("Mematikan lampu dan kipas saat ruangan kosong."),
                    };
                    return s;
                }(),
                callout(QStringLiteral("Ingat ini"), QString(),
                        QStringLiteral("Perubahan besar tidak menunggu satu orang sempurna. "
                                       "Ia dimulai dari banyak orang yang konsisten melakukan hal "
                                       "kecil.")),
            };
            l.takeawayTitle = QStringLiteral("Tanggung jawab");
            l.takeawayBody = QStringLiteral("Tempat yang kita tinggali mencerminkan kebiasaan "
                                            "kita setiap hari.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("mendengarkan-dengan-sabar");
            l.category = QStringLiteral("sosial");
            l.eyebrow = QStringLiteral("Etika Sosial");
            l.title = QStringLiteral("Mendengarkan Itu Bentuk Peduli");
            l.summary = QStringLiteral("Berhenti sejenak dan dengarkan sebelum menjawab, agar teman merasa benar-benar didengar.");
            l.minutes = 5;
            l.progress = 40;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Dengar sebelum menjawab"),
                          QStringLiteral("Sering kita menyusun jawaban saat teman masih bercerita. Akibatnya, kita menanggapi kalimat pertama, bukan cerita yang ingin disampaikannya. Mendengarkan dengan sabar berarti menunda keinginan memberi saran sampai orang lain selesai.")),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Seorang teman duduk di kantin dan bercerita soal tugas yang menumpuk. Kamu punya solusi yang bagus, tetapi ia baru saja mulai. Kalau kamu memotongnya, ia mungkin berhenti dan merasa ceritanya tidak penting.")),
                numbered(QStringLiteral("Kebiasaan yang membantu"),
                         {QStringLiteral("Simpulkan ulang apa yang kamu dengar sebelum menanggapi."),
                          QStringLiteral("Tanyakan apakah ia ingin didengar atau ingin saran."),
                          QStringLiteral("Berhenti menatap ponsel selama percakapan berlangsung.")}),
            };
            l.takeawayTitle = QStringLiteral("Kehadiran");
            l.takeawayBody = QStringLiteral("Mendengarkan dengan sabar sering lebih berharga daripada jawaban yang cepat.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("terima-kasih-yang-tulus");
            l.category = QStringLiteral("sosial");
            l.eyebrow = QStringLiteral("Etika Sosial");
            l.title = QStringLiteral("Terima Kasih yang Sampai");
            l.summary = QStringLiteral("Ucapan kecil yang disampaikan dengan tulus bisa meninggalkan kesan lebih lama dari yang dibayangkan.");
            l.minutes = 4;
            l.progress = 0;
            l.totalSections = 2;
            l.sections = {
                paragraph(QStringLiteral("Ucapan yang jadi kebiasaan"),
                          QStringLiteral("Terima kasih bukan sekadar formalitas. Saat kamu menyebutkan secara spesifik apa yang dibantu, orang lain tahu bahwa perhatiannya terlihat. Kalimat yang singkat tetapi jujur lebih berarti daripada ucapan panjang yang diucapkan tanpa arah.")),
                numbered(QStringLiteral("Cara mengucapkannya"),
                         {QStringLiteral("Sebutkan apa yang kamu hargai, bukan hanya mengatakan terima kasih."),
                          QStringLiteral("Ucapkan langsung atau tulis pesan singkat di hari yang sama."),
                          QStringLiteral("Ulangi kebiasaan ini sampai terasa alami, bukan dipaksakan.")}),
            };
            l.takeawayTitle = QStringLiteral("Perhatian");
            l.takeawayBody = QStringLiteral("Mengucapkan terima kasih adalah cara paling murah untuk membuat orang merasa dihargai.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("hormat-perbedaan");
            l.category = QStringLiteral("sosial");
            l.eyebrow = QStringLiteral("Etika Sosial");
            l.title = QStringLiteral("Hormat Perbedaan di Ruang Diskusi");
            l.summary = QStringLiteral("Menanggapi pendapat yang berbeda tanpa merendahkan membuat diskusi tetap aman untuk semua.");
            l.minutes = 6;
            l.progress = 100;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Bedanya pendapat dan serangan"),
                          QStringLiteral("Dalam diskusi kelas, pendapat boleh bertabrakan. Yang tidak boleh adalah mengubah beda pendapat menjadi serangan pada orangnya. Kalau kamu menyanggah ide dengan alasan, diskusi tetap berjalan; kalau kamu menyanggah orangnya, diskusi berhenti.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Yang bisa kamu lakukan");
                    s.caption = QStringLiteral("Diskusi yang sehat");
                    s.bullets = {
                        QStringLiteral("Awali tanggapan dengan mengulang poin yang kamu tangkap."),
                        QStringLiteral("Berikan alasan, bukan label seperti bodoh atau naif."),
                        QStringLiteral("Akui bagian dari pendapat lawan bicara yang memang benar."),
                    };
                    return s;
                }(),
                callout(QStringLiteral("Ingat ini"), QString(),
                        QStringLiteral("Tujuan diskusi adalah memahami, bukan memenangkan. Kamu bisa tetap bertahan pada pendapatmu tanpa membuat orang lain malu.")),
            };
            l.takeawayTitle = QStringLiteral("Toleransi");
            l.takeawayBody = QStringLiteral("Beda pendapat bukan ancaman selama kamu masih menjaga martabat lawan bicara.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("cek-sumber-dulu");
            l.category = QStringLiteral("digital");
            l.eyebrow = QStringLiteral("Etika Digital");
            l.title = QStringLiteral("Cek Sumber Sebelum Memercayai");
            l.summary = QStringLiteral("Kabar yang cepat belum tentu benar; sedikit pengecekan mencegah kamu menyebarkan kesalahan.");
            l.minutes = 5;
            l.progress = 60;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Kecepatan bukan kepastian"),
                          QStringLiteral("Kabar yang viral sering datang tanpa sumber yang jelas. Potongan layar bisa dipotong dari konteksnya, dan judul yang provokatif biasanya dibaca lebih dulu daripada isinya. Meluangkan waktu untuk mengecek bukan berarti lambat, tetapi berhati-hati.")),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Grup kelas menerima tangkapan layar yang menyebutkan kampus akan libur selama seminggu. Belum ada pengumuman resmi, tetapi beberapa teman sudah membagikannya ke grup lain.")),
                numbered(QStringLiteral("Langkah singkat sebelum membagikan"),
                         {QStringLiteral("Cari pengumuman resmi dari sumber kampus."),
                          QStringLiteral("Lihat tanggal kejadian apakah kabar itu lama."),
                          QStringLiteral("Tanya pengirim dari mana ia mendapat informasi.")}),
            };
            l.takeawayTitle = QStringLiteral("Ketelitian");
            l.takeawayBody = QStringLiteral("Mencegah satu kabar palsu menyebar sama berharganya dengan membuat kabar baik.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("nada-dalam-tulisan");
            l.category = QStringLiteral("digital");
            l.eyebrow = QStringLiteral("Etika Digital");
            l.title = QStringLiteral("Nada dalam Tulisan");
            l.summary = QStringLiteral("Tanpa ekspresi wajah, kalimat yang bercanda mudah terbaca sebagai sindiran; pilih kata dengan sengaja.");
            l.minutes = 4;
            l.progress = 0;
            l.totalSections = 2;
            l.sections = {
                paragraph(QStringLiteral("Yang hilang di layar"),
                          QStringLiteral("Saat berbicara, nada suara dan ekspresi membantu orang menangkap maksudmu. Di chat, keduanya tidak ada. Kalimat yang kamu anggap lucu bisa terbaca sebagai ejekan, terutama saat diterima orang yang sedang lelah.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Biar pesanmu terbaca seperti maksudmu");
                    s.caption = QStringLiteral("Kebiasaan yang membantu");
                    s.bullets = {
                        QStringLiteral("Tulis kalimat lengkap daripada potongan kata yang mudah disalahartikan."),
                        QStringLiteral("Tambahkan konteks sebelum bercanda supaya arahnya jelas."),
                        QStringLiteral("Baca ulang pesan sebelum mengirim, bayangkan orang yang menerimanya."),
                    };
                    return s;
                }(),
            };
            l.takeawayTitle = QStringLiteral("Kejelasan");
            l.takeawayBody = QStringLiteral("Maksud yang baik perlu dibungkus kata-kata yang juga terasa baik.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("grup-yang-sehat");
            l.category = QStringLiteral("digital");
            l.eyebrow = QStringLiteral("Etika Digital");
            l.title = QStringLiteral("Menjaga Grup Tetap Nyaman");
            l.summary = QStringLiteral("Grup kelas milik bersama; caramu memakainya menentukan apakah teman betah membacanya.");
            l.minutes = 5;
            l.progress = 40;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Ruang yang bersama"),
                          QStringLiteral("Grup chat bukan tempat menyimpan semua pikiran yang muncul. Pesan yang terlalu malam, foto tanpa alasan, atau balasan beruntun bisa mengganggu orang yang sedang belajar atau istirahat.")),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Pukul 23.00 kamu mendapat ide untuk tugas kelompok dan langsung mengirim lima pesan berturut-turut. Beberapa teman besok pagi harus masuk kelas lebih awal.")),
                numbered(QStringLiteral("Sebelum mengirim ke grup"),
                         {QStringLiteral("Tanya apakah pesan ini benar-benar perlu dibaca semua orang."),
                          QStringLiteral("Kumpulkan pikiranmu jadi satu pesan yang ringkas."),
                          QStringLiteral("Simpan draft dan kirim besok pagi bila tidak mendesak.")}),
            };
            l.takeawayTitle = QStringLiteral("Empati digital");
            l.takeawayBody = QStringLiteral("Menahan pesan semalam juga bentuk menghargai waktu teman.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("karya-sendiri");
            l.category = QStringLiteral("akademik");
            l.eyebrow = QStringLiteral("Etika Akademik");
            l.title = QStringLiteral("Karya Sendiri, Bangga Sendiri");
            l.summary = QStringLiteral("Mengutip sumber dengan benar membuat hasil karyamu jujur dan bisa dipertanggungjawabkan.");
            l.minutes = 6;
            l.progress = 60;
            l.totalSections = 4;
            l.sections = {
                paragraph(QStringLiteral("Kenapa kutipan penting"),
                          QStringLiteral("Tulisan ilmiah dibangun di atas karya orang lain. Mengutip bukan tanda bahwa kamu tidak mampu, melainkan tanda bahwa kamu tahu siapa yang mengatakan apa. Tanpa kutipan, pembaca tidak bisa membedakan idemu dari ide orang lain.")),
                numbered(QStringLiteral("Yang perlu dicatat saat membaca"),
                         {QStringLiteral("Tulis nama penulis, tahun, dan halaman sejak awal."),
                          QStringLiteral("Tandai kalimat yang kamu pinjam agar tidak tercampur dengan kalimatmu."),
                          QStringLiteral("Simpan tautan atau foto sumber supaya bisa ditelusuri kembali.")}),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Kamu menemukan paragraf yang pas di jurnal, lalu menyalinnya ke laporan dengan sedikit mengganti kata. Kalimat itu tetap milik penulis asalnya, berapa pun kata yang kamu ubah.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Kebiasaan yang aman");
                    s.caption = QStringLiteral("Karya yang tetap milikmu");
                    s.bullets = {
                        QStringLiteral("Letakkan tanda kutip untuk kalimat yang diambil persis."),
                        QStringLiteral("Tulis ulang dengan kalimatmu, lalu sebut sumbernya."),
                        QStringLiteral("Periksa daftar pustaka sebelum mengumpulkan tugas."),
                    };
                    return s;
                }(),
            };
            l.takeawayTitle = QStringLiteral("Integritas");
            l.takeawayBody = QStringLiteral("Karya yang bisa kamu pertanggungjawabkan jauh lebih berharga daripada nilai yang dipinjam.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("bertanya-dengan-sopan");
            l.category = QStringLiteral("akademik");
            l.eyebrow = QStringLiteral("Etika Akademik");
            l.title = QStringLiteral("Bertanya Tanpa Menguasai Kelas");
            l.summary = QStringLiteral("Pertanyaan yang tepat membuat diskusi hidup, bukan membuat dosen dan teman menunggu terlalu lama.");
            l.minutes = 5;
            l.progress = 0;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Bertanya adalah bagian dari belajar"),
                          QStringLiteral("Rasa ingin tahu yang kamu simpan sendiri hanya membantu dirimu. Pertanyaan yang kamu sampaikan bisa membantu teman yang juga bingung tetapi tidak berani bertanya. Yang perlu dijaga adalah cara dan waktunya.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Pertanyaan yang membantu banyak orang");
                    s.caption = QStringLiteral("Bertanya dengan bijak");
                    s.bullets = {
                        QStringLiteral("Rangkum dulu bagian yang belum kamu pahami sebelum bertanya."),
                        QStringLiteral("Tanyakan di sesi tanya jawab agar alur kuliah tidak terputus."),
                        QStringLiteral("Terima jawaban dengan catatan, bukan dengan debat panjang."),
                    };
                    return s;
                }(),
                numbered(QStringLiteral("Sebelum mengangkat tangan"),
                         {QStringLiteral("Periksa apakah jawabannya ada di slide atau bacaan."),
                          QStringLiteral("Rumuskan satu pertanyaan, bukan lima sekaligus."),
                          QStringLiteral("Gunakan kalimat singkat supaya dosen mudah menangkapnya.")}),
            };
            l.takeawayTitle = QStringLiteral("Rasa ingin tahu");
            l.takeawayBody = QStringLiteral("Pertanyaan yang baik adalah hadiah untuk seluruh kelas, bukan hanya untukmu.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("pinjam-catatan-dengan-izin");
            l.category = QStringLiteral("akademik");
            l.eyebrow = QStringLiteral("Etika Akademik");
            l.title = QStringLiteral("Pinjam Catatan, Bukan Mencontoh");
            l.summary = QStringLiteral("Membuka catatan teman boleh dilakukan asal dengan izin dan batas yang jelas.");
            l.minutes = 4;
            l.progress = 100;
            l.totalSections = 2;
            l.sections = {
                paragraph(QStringLiteral("Izin membuat batas menjadi jelas"),
                          QStringLiteral("Catatan teman adalah hasil dari cara belajarnya. Meminjamnya untuk melengkapi bagian yang kamu lewatkan sangat wajar, tetapi mengambilnya tanpa bertanya membuatnya merasa diperas. Izin singkat biasanya cukup untuk menjaga hubungan tetap nyaman.")),
                callout(QStringLiteral("Ingat ini"), QString(),
                        QStringLiteral("Membaca catatan teman untuk memahami materi berbeda dengan menyalin seluruh isinya sebagai karyamu sendiri. Bedanya ada pada izin dan pada apa yang kamu tulis ulang.")),
            };
            l.takeawayTitle = QStringLiteral("Batas yang jelas");
            l.takeawayBody = QStringLiteral("Bertanya dulu adalah cara sederhana membuat bantuan terasa menyenangkan bagi dua pihak.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("ruang-kelas-bersih");
            l.category = QStringLiteral("fasilitas");
            l.eyebrow = QStringLiteral("Fasilitas Umum");
            l.title = QStringLiteral("Ruang Kelas Kita Bersama");
            l.summary = QStringLiteral("Kebersihan ruang kelas bukan tugas satu orang; semua yang memakainya ikut menjaganya.");
            l.minutes = 4;
            l.progress = 0;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Kenyamanan yang ikut kamu bawa pulang"),
                          QStringLiteral("Ruang kelas dipakai bergantian oleh banyak orang. Kertas yang tertinggal, botol di bawah kursi, dan papan tulis yang tidak dihapus membuat kelas berikutnya mulai dengan kondisi yang kurang nyaman.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Kebiasaan sebelum meninggalkan kelas");
                    s.caption = QStringLiteral("Praktik kecil");
                    s.bullets = {
                        QStringLiteral("Bawa pulang botol dan bungkus makananmu."),
                        QStringLiteral("Hapus bagian papan yang tidak lagi dipakai."),
                        QStringLiteral("Rapikan kursi yang kamu geser saat berdiskusi."),
                    };
                    return s;
                }(),
                callout(QStringLiteral("Ingat ini"), QString(),
                        QStringLiteral("Menjaga ruang tetap rapi tidak membutuhkan waktu lama. Yang dibutuhkan hanyalah kebiasaan melihat sekeliling sebelum keluar.")),
            };
            l.takeawayTitle = QStringLiteral("Kepedulian");
            l.takeawayBody = QStringLiteral("Ruang yang rapi membuat semua orang lebih siap belajar, termasuk kamu.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("pemakaian-ruang-bersama");
            l.category = QStringLiteral("fasilitas");
            l.eyebrow = QStringLiteral("Fasilitas Umum");
            l.title = QStringLiteral("Atur Jadwal, Bukan Mengklaim");
            l.summary = QStringLiteral("Memesan ruang bersama secara adil memberi setiap kelompok kesempatan yang sama.");
            l.minutes = 5;
            l.progress = 40;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Ruang tidak punya pemilik tetap"),
                          QStringLiteral("Ruang diskusi dan laboratorium dipakai banyak kelompok. Saat satu kelompok memesan tanpa mencatatnya, kelompok lain datang dan harus mencari tempat lain. Kebingungan seperti ini bisa dicegah dengan aturan yang sederhana.")),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Kamu memesan ruang diskusi untuk besok pagi, tetapi lupa mencatatnya di buku jadwal. Kelompok lain sudah lebih dulu mengisi dan mulai bekerja saat kamu datang.")),
                numbered(QStringLiteral("Agar jadwal tetap adil"),
                         {QStringLiteral("Catat pemesanan di tempat yang bisa dilihat semua orang."),
                          QStringLiteral("Cantumkan jam mulai dan selesai, bukan hanya tanggal."),
                          QStringLiteral("Batalkan segera bila rencana berubah supaya ruang bisa dipakai orang lain.")}),
            };
            l.takeawayTitle = QStringLiteral("Kesepakatan");
            l.takeawayBody = QStringLiteral("Aturan yang diikuti bersama membuat ruang bersama benar-benar bisa dipakai bersama.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("tidak-menumpuk-kursi");
            l.category = QStringLiteral("fasilitas");
            l.eyebrow = QStringLiteral("Fasilitas Umum");
            l.title = QStringLiteral("Kursi Bukan Milik Sendiri");
            l.summary = QStringLiteral("Menandai kursi dengan barang bukan cara yang adil untuk mendapat tempat di ruang penuh.");
            l.minutes = 5;
            l.progress = 60;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Tanda yang menimbulkan ketidakpastian"),
                          QStringLiteral("Di ruang yang penuh, kursi yang ditinggali tas atau tisu membuat orang lain ragu boleh duduk atau tidak. Mereka akhirnya berdiri, sementara kursi itu kosong tanpa pemilik yang jelas.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Negative;
                    s.heading = QStringLiteral("Kebiasaan yang sebaiknya dihentikan");
                    s.caption = QStringLiteral("Yang sering tanpa sadar kita lakukan");
                    s.bullets = {
                        QStringLiteral("Meninggalkan barang untuk mengklaim kursi sebelum datang."),
                        QStringLiteral("Menyimpan tempat untuk teman tanpa memberi tahu siapa pun."),
                        QStringLiteral("Memindahkan kursi yang sudah dipakai orang lain."),
                    };
                    return s;
                }(),
                numbered(QStringLiteral("Cara yang lebih adil"),
                         {QStringLiteral("Duduk di kursi yang kosong bila tidak ada pemilik yang jelas."),
                          QStringLiteral("Tanya dulu sebelum memindahkan barang orang lain."),
                          QStringLiteral("Bila perlu menyimpan tempat, beri keterangan yang jelas dan sementara.")}),
            };
            l.takeawayTitle = QStringLiteral("Keadilan");
            l.takeawayBody = QStringLiteral("Tempat bersama sebaiknya diisi oleh orang yang benar-benar hadir.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("helm-dan-sabuk");
            l.category = QStringLiteral("berkendara");
            l.eyebrow = QStringLiteral("Berkendara");
            l.title = QStringLiteral("Helm dan Sabuk, Dua Kebiasaan Sederhana");
            l.summary = QStringLiteral("Alat pelindung yang dipakai dengan benar memberi perlindungan jauh lebih besar daripada sekadar memenuhi aturan.");
            l.minutes = 5;
            l.progress = 0;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Perlindungan yang sering dianggap remeh"),
                          QStringLiteral("Helm yang hanya diletakkan di kepala tanpa talinya diikat tidak banyak melindungi. Sabuk yang dipasang longgar juga bisa membuat tubuh terlempar saat kendaraan berhenti mendadak. Keduanya baru bekerja kalau dipakai sebagaimana mestinya.")),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Perjalanan hanya lima menit ke kampus. Kamu memakai helm tetapi lupa mengikat talinya, dengan alasan sebentar lagi sampai.")),
                numbered(QStringLiteral("Sebelum mesin dinyalakan"),
                         {QStringLiteral("Ikat tali helm hingga dagu terasa pas."),
                          QStringLiteral("Pasang sabuk sampai terdengar bunyi klik."),
                          QStringLiteral("Pastikan penumpang ikut memakai alat pelindung.")}),
            };
            l.takeawayTitle = QStringLiteral("Keselamatan");
            l.takeawayBody = QStringLiteral("Perjalanan pendek tidak membuat risiko menjadi lebih kecil.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("ponsel-di-jalan");
            l.category = QStringLiteral("berkendara");
            l.eyebrow = QStringLiteral("Berkendara");
            l.title = QStringLiteral("Ponsel Bisa Menunggu");
            l.summary = QStringLiteral("Membaca pesan saat berkendara mengambil perhatian yang seharusnya untuk jalan di depanmu.");
            l.minutes = 4;
            l.progress = 100;
            l.totalSections = 2;
            l.sections = {
                paragraph(QStringLiteral("Perhatian yang terbagi"),
                          QStringLiteral("Saat kamu menatap layar, mata dan pikiran tidak lagi sepenuhnya di jalan. Dalam beberapa detik saja, lampu bisa berubah atau pejalan kaki bisa melangkah. Balasan pesan bisa ditunda, tetapi kecelakaan tidak bisa dibatalkan.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Negative;
                    s.heading = QStringLiteral("Kebiasaan yang perlu diubah");
                    s.caption = QStringLiteral("Risiko yang sering dianggap kecil");
                    s.bullets = {
                        QStringLiteral("Membaca chat saat motor berhenti di lampu merah."),
                        QStringLiteral("Memegang ponsel sambil menyetir dengan satu tangan."),
                        QStringLiteral("Membuka peta di tengah perjalanan tanpa berhenti dulu."),
                    };
                    return s;
                }(),
            };
            l.takeawayTitle = QStringLiteral("Fokus");
            l.takeawayBody = QStringLiteral("Berhenti sejenak untuk menjawab pesan jauh lebih aman daripada menjawabnya sambil bergerak.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("beri-ruang-pejalan");
            l.category = QStringLiteral("berkendara");
            l.eyebrow = QStringLiteral("Berkendara");
            l.title = QStringLiteral("Beri Ruang untuk Pejalan");
            l.summary = QStringLiteral("Mengalah di zebra cross adalah kebiasaan kecil yang melindungi mereka yang paling rentan di jalan.");
            l.minutes = 6;
            l.progress = 40;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Yang lebih rentan di jalan"),
                          QStringLiteral("Pejalan kaki dan pesepeda tidak punya baja di sekitar tubuh seperti pengendara mobil. Ketika keduanya bertemu, kendaraan yang lebih besar seharusnya lebih dulu mengalah. Memberi ruang bukan soal kecepatan, melainkan soal siapa yang bisa lebih terluka.")),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Seorang lansia sedang menyeberang di zebra cross. Lampu untuk kendaraan masih hijau, tetapi ia sudah setengah jalan dan berjalan lambat.")),
                numbered(QStringLiteral("Kebiasaan yang melindungi"),
                         {QStringLiteral("Berhenti sebelum zebra cross bila ada pejalan kaki."),
                          QStringLiteral("Tunggu sampai pejalan kaki benar-benar sampai di seberang."),
                          QStringLiteral("Berhenti lebih jauh dari persimpangan agar pesepeda tetap terlihat.")}),
            };
            l.takeawayTitle = QStringLiteral("Perhatian");
            l.takeawayBody = QStringLiteral("Mengalah beberapa detik bisa mencegah luka yang bertahan lama.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("hemat-air");
            l.category = QStringLiteral("lingkungan");
            l.eyebrow = QStringLiteral("Lingkungan");
            l.title = QStringLiteral("Air yang Kita Hemat");
            l.summary = QStringLiteral("Menutup kran saat menyikat gigi adalah kebiasaan singkat yang manfaatnya bertahan setiap hari.");
            l.minutes = 4;
            l.progress = 0;
            l.totalSections = 2;
            l.sections = {
                paragraph(QStringLiteral("Yang mengalir tanpa terasa"),
                          QStringLiteral("Air yang mengalir saat kamu menyikat gigi atau mencuci tangan sering terlalu cepat untuk disadari. Dalam satu menit, jumlahnya bisa cukup untuk kebutuhan orang lain. Menghemat air bukan berarti berhenti mencuci, melainkan menggunakan seperlunya.")),
                numbered(QStringLiteral("Kebiasaan yang mudah dilakukan"),
                         {QStringLiteral("Tutup kran saat menyikat gigi dan menyabun."),
                          QStringLiteral("Gunakan ember bila mencuci di genteng atau halaman."),
                          QStringLiteral("Laporkan kran bocor di asrama atau kantin agar segera diperbaiki.")}),
            };
            l.takeawayTitle = QStringLiteral("Konsistensi");
            l.takeawayBody = QStringLiteral("Air yang hemat hari ini adalah cadangan untuk hari-hari berikutnya.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("kertas-bijak");
            l.category = QStringLiteral("lingkungan");
            l.eyebrow = QStringLiteral("Lingkungan");
            l.title = QStringLiteral("Bijak Memakai Kertas");
            l.summary = QStringLiteral("Mencetak secukupnya dan memakai dua sisi mengurangi sampah yang harus dibuang kampus.");
            l.minutes = 5;
            l.progress = 60;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Lembar yang mudah terlupakan"),
                          QStringLiteral("Satu lembar yang dicetak sekali dan dibuang setelah dipakai terlihat kecil. Namun ribuan lembar seperti itu setiap minggu menjadi tumpukan sampah yang harus diangkut dan diolah.")),
                callout(QStringLiteral("Bayangkan situasi ini"), QString(),
                        QStringLiteral("Kamu mencetak sepuluh eksemplar bahan diskusi, tetapi ternyata hanya lima orang yang hadir. Sisa lima lembar dibuang begitu saja setelah kelas selesai.")),
                [&] {
                    LessonSection s;
                    s.kind = LessonSection::Positive;
                    s.heading = QStringLiteral("Kebiasaan yang bisa langsung dipakai");
                    s.caption = QStringLiteral("Lebih sedikit, lebih berguna");
                    s.bullets = {
                        QStringLiteral("Cetak sesuai jumlah orang yang benar-benar hadir."),
                        QStringLiteral("Aktifkan pencetakan dua sisi untuk naskah yang panjang."),
                        QStringLiteral("Simpan draf di layar dan baru cetak bila diperlukan."),
                    };
                    return s;
                }(),
            };
            l.takeawayTitle = QStringLiteral("Kesederhanaan");
            l.takeawayBody = QStringLiteral("Kertas yang dipakai secukupnya memberi ruang lebih lega bagi tempat pembuangan.");
            v.append(l);
        }

        {
            Lesson l;
            l.slug = QStringLiteral("pohon-di-kampus");
            l.category = QStringLiteral("lingkungan");
            l.eyebrow = QStringLiteral("Lingkungan");
            l.title = QStringLiteral("Pohon yang Kita Rawat");
            l.summary = QStringLiteral("Merawat tanaman di kampus adalah investasi kecil untuk udara yang lebih sejuk dan tempat berteduh.");
            l.minutes = 5;
            l.progress = 100;
            l.totalSections = 3;
            l.sections = {
                paragraph(QStringLiteral("Manfaat yang tumbuh perlahan"),
                          QStringLiteral("Pohon tidak memberi hasil dalam seminggu. Manfaatnya baru terasa setelah bertahun-tahun: udara lebih sejuk, tanah lebih kuat menahan air, dan ada tempat berteduh saat hujan atau panas.")),
                numbered(QStringLiteral("Cara ikut merawat"),
                         {QStringLiteral("Siram tanaman di depan kelas bergantian dengan teman."),
                          QStringLiteral("Jangan mematahkan ranting untuk membuat jalan lebih pendek."),
                          QStringLiteral("Ikut kegiatan penanaman yang diadakan kampus bila ada kesempatan.")}),
                callout(QStringLiteral("Ingat ini"), QString(),
                        QStringLiteral("Merawat pohon tidak harus mulai dengan menanam. Menjaga yang sudah ada juga bentuk kepedulian yang sama besarnya.")),
            };
            l.takeawayTitle = QStringLiteral("Warisan");
            l.takeawayBody = QStringLiteral("Tempat teduh yang kamu rawat hari ini bisa dinikmati orang yang belum kamu temui.");
            v.append(l);
        }

        return v;
    }();
    return list;
}

const Lesson &lesson(const QString &slug)
{
    for (const Lesson &l : lessons())
        if (l.slug == slug)
            return l;
    return lessons().first();
}

const QVector<Quiz> &quizzes()
{
    static const QVector<Quiz> list = [] {
        QVector<Quiz> v;
        Quiz q;
        q.title = QStringLiteral("Pilihan ganda dalam 3 menit.");
        q.category = QStringLiteral("Etika Akademik");
        q.minutes = 3;
        q.points = 30;
        q.questions = {
            [] {
                QuizQuestion item;
                item.prompt = QStringLiteral(
                    "Kamu sedang mengerjakan ujian tanpa pengawasan dosen. Teman di "
                    "sebelahmu menawarkan jawaban untuk soal yang sulit. Apa yang paling "
                    "tepat kamu lakukan?");
                item.options = {{QStringLiteral("A"), QStringLiteral("Menolak dengan sopan dan mengerjakan sendiri.")},
                                {QStringLiteral("B"), QStringLiteral("Menerima jawaban agar nilaimu lebih tinggi.")},
                                {QStringLiteral("C"), QStringLiteral("Menyalin hanya soal yang sulit agar tidak ketahuan.")}};
                item.answer = 0;
                item.explanation = QStringLiteral(
                    "Menolak dengan sopan menjaga kejujuranmu sekaligus menghargai teman "
                    "yang menawarkan bantuan. Nilai ujian seharusnya mencerminkan "
                    "kemampuanmu sendiri.");
                return item;
            }(),
            [] {
                QuizQuestion item;
                item.prompt = QStringLiteral(
                    "Di grup kelas beredar rekaman yang mempermalukan seorang teman. "
                    "Apa yang kamu lakukan?");
                item.options = {{QStringLiteral("A"), QStringLiteral("Meneruskan ke grup lain agar semua tahu.")},
                                {QStringLiteral("B"), QStringLiteral("Tidak meneruskan dan menanyakan kondisi teman itu.")},
                                {QStringLiteral("C"), QStringLiteral("Menyimpan sendiri tanpa memberi tahu siapa pun.")}};
                item.answer = 1;
                item.explanation = QStringLiteral(
                    "Tidak menyebarkan rekaman melindungi privasi dan martabat orang lain. "
                    "Menanyakan kondisinya menunjukkan kepedulian yang nyata.");
                return item;
            }(),
            [] {
                QuizQuestion item;
                item.prompt = QStringLiteral(
                    "Kamu terlambat 15 menit ke kelas. Dosen sedang menjelaskan materi. "
                    "Apa langkah yang paling menghargai semua orang di ruangan?");
                item.options = {{QStringLiteral("A"), QStringLiteral("Masuk sambil meminta maaf, lalu duduk di belakang.")},
                                {QStringLiteral("B"), QStringLiteral("Menunggu jeda dosen, masuk dengan tenang, dan menyusul catatan.")},
                                {QStringLiteral("C"), QStringLiteral("Tidak masuk dan menunggu kelas berikutnya.")}};
                item.answer = 1;
                item.explanation = QStringLiteral(
                    "Masuk saat ada jeda mengurangi gangguan, sementara menyusul catatan "
                    "menunjukkan tanggung jawab atas materi yang tertinggal.");
                return item;
            }(),
            [] {
                QuizQuestion item;
                item.prompt = QStringLiteral(
                    "Antrean kantin panjang dan kelasmu sebentar lagi dimulai. Temanmu di "
                    "depan memanggil agar kamu menyalip. Sikapmu?");
                item.options = {{QStringLiteral("A"), QStringLiteral("Menyalip karena teman sendiri yang mempersilakan.")},
                                {QStringLiteral("B"), QStringLiteral("Menolak dan tetap di belakang antrean.")},
                                {QStringLiteral("C"), QStringLiteral("Meminta orang di belakang mengalah.")}};
                item.answer = 1;
                item.explanation = QStringLiteral(
                    "Antrean adalah kesepakatan bersama. Menyalip memindahkan waktu tunggu "
                    "ke orang yang tidak memilih untuk menunggu lebih lama.");
                return item;
            }(),
            [] {
                QuizQuestion item;
                item.prompt = QStringLiteral(
                    "Jalan terlihat sepi dan lampu lalu lintas baru berubah merah. Apa "
                    "keputusan yang paling aman?");
                item.options = {{QStringLiteral("A"), QStringLiteral("Tetap berhenti sampai lampu hijau.")},
                                {QStringLiteral("B"), QStringLiteral("Menerobos karena tidak ada kendaraan lain.")},
                                {QStringLiteral("C"), QStringLiteral("Menerobos sambil memperhatikan kanan-kiri.")}};
                item.answer = 0;
                item.explanation = QStringLiteral(
                    "Lampu merah mengatur urutan yang membuat semua pengguna jalan bisa "
                    "memprediksi gerakan satu sama lain. Sepi bukan alasan untuk melewatinya.");
                return item;
            }(),
        };
        v.append(q);
        return v;
    }();
    return list;
}

const QVector<Simulation> &simulations()
{
    static const QVector<Simulation> list = [] {
        QVector<Simulation> v;

        {
            Simulation s;
            s.slug = "ujian-tanpa-pengawasan";
            s.category = QStringLiteral("Etika Akademik");
            s.valueName = QStringLiteral("Integritas");
            s.valueLine = QStringLiteral("Tetap jujur, meski tak dilihat.");
            s.title = QStringLiteral("Jujur, meski tak ada yang melihat.");
            s.situation = QStringLiteral(
                "Ujian tanpa pengawasan dosen, teman di sebelahmu menawarkan jawaban.");
            s.prompt = QStringLiteral(
                "Kamu sudah belajar, tetapi ada beberapa soal yang sulit. Temanmu berbisik, "
                "\u201CPakai jawaban saja, dosennya sedang keluar.\u201D Kamu tahu aturan ujian "
                "melarang bekerja sama.");
            s.illustration = QStringLiteral("ujian");
            s.minutes = 3;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Menolak dengan sopan dan mengerjakan ujian sendiri."),
                 QStringLiteral("Kamu menjaga kejujuran dan menghargai usahamu sendiri. Hasil "
                                "ujian mencerminkan kemampuanmu yang sesungguhnya."),
                 QStringLiteral("Kepercayaan dosen dan teman tetap terjaga, dan kamu tahu "
                                "bagian mana yang benar-benar perlu dipelajari."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Menerima jawaban agar nilai ujian lebih tinggi."),
                 QStringLiteral("Nilaimu naik, tetapi hasil itu tidak menunjukkan pemahamanmu. "
                                "Kesenjangan itu akan terasa di ujian berikutnya."),
                 QStringLiteral("Kamu kehilangan kesempatan mengetahui bagian yang belum "
                                "dikuasai, dan kepercayaan diri tumbuh dari angka yang bukan milikmu."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Menyalin hanya soal yang sulit agar tidak ketahuan."),
                 QStringLiteral("Kompromi kecil tetap kompromi. Batas yang kamu geser hari ini "
                                "lebih mudah digeser lagi lain kali."),
                 QStringLiteral("Kamu belajar bahwa aturan bisa ditawar selama tidak ada yang "
                                "melihat, dan itu kebiasaan yang sulit dilepas."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih untuk jujur");
            s.reflectionBody = QStringLiteral(
                "Kamu menjaga kejujuran dan menghargai usahamu sendiri. Meski mungkin tidak "
                "semua jawaban benar, hasil ujian mencerminkan kemampuanmu yang sesungguhnya.");
            s.outcomes = {
                QStringLiteral("Kepercayaan tetap terjaga. Dosen dan teman dapat mengandalkan "
                               "kejujuranmu."),
                QStringLiteral("Kamu tahu yang perlu dipelajari. Hasil ujian membantu mengenali "
                               "pemahamanmu, bukan orang lain."),
                QStringLiteral("Kamu menjadi contoh yang baik. Menolak dengan sopan menunjukkan "
                               "bahwa jujur masih layak diperjuangkan."),
            };
            s.questionChecks = {
                QStringLiteral("Kepercayaan tetap terjaga. Dosen dan teman dapat mengandalkan kejujuranmu."),
                QStringLiteral("Kamu tahu yang perlu dipelajari. Hasil ujian membantu mengenali pemahamanmu."),
                QStringLiteral("Kamu menjadi contoh yang baik. Menolak dengan sopan menunjukkan bahwa jujur itu mungkin."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = "satu-kelompok";
            s.category = QStringLiteral("Tanggung Jawab");
            s.valueName = QStringLiteral("Tanggung jawab");
            s.valueLine = QStringLiteral("Janji kecil yang kamu tepati.");
            s.title = QStringLiteral("Satu kelompok, satu komitmen.");
            s.situation = QStringLiteral("Tugas kelompok dikumpulkan besok pagi, dua anggota belum mengirim bagiannya.");
            s.prompt = QStringLiteral(
                "Kamu koordinator kelompok. Dua anggota belum mengirim bagian mereka dan "
                "belum membalas pesan sejak sore. Waktu pengumpulan tinggal satu malam.");
            s.illustration = QStringLiteral("kelompok");
            s.minutes = 4;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Menghubungi mereka, menanyakan kendala, lalu membagi ulang sisa pekerjaan."),
                 QStringLiteral("Beban dibagi ulang dan kelompok tetap selesai. Kamu juga tahu "
                                "kendala yang sebenarnya sebelum menilai."),
                 QStringLiteral("Semua orang punya kesempatan menyelesaikan bagiannya, dan "
                                "kamu memimpin dengan bertanya sebelum menuduh."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Mengerjakan semua bagian sendiri tanpa memberi kabar."),
                 QStringLiteral("Tugas selesai, tetapi kamu kelelahan dan dua anggota itu tidak "
                                "belajar apa pun."),
                 QStringLiteral("Pekerjaan tertolong malam ini, namun pola yang sama akan "
                                "terulang di tugas berikutnya."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Menulis nama mereka tanpa bagian, lalu melaporkannya ke dosen."),
                 QStringLiteral("Konflik terbuka sebelum kamu tahu penyebabnya. Kelompok kehilangan "
                                "kesempatan menyelesaikan masalah sendiri."),
                 QStringLiteral("Kamu benar soal aturan, tetapi melewatkan langkah pertama: "
                                "bertanya."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih untuk bertanggung jawab");
            s.reflectionBody = QStringLiteral(
                "Menghubungi lebih dulu membuat masalah terlihat apa adanya, lalu membagi "
                "ulang pekerjaan menyelamatkan tenggat tanpa mengorbankan siapa pun.");
            s.outcomes = {
                QStringLiteral("Tenggat tetap terpenuhi karena beban dibagi ulang lebih awal."),
                QStringLiteral("Kedua anggota tahu apa yang harus dilakukan, bukan hanya bahwa "
                               "mereka terlambat."),
                QStringLiteral("Kepercayaan kelompok tumbuh dari cara kamu menangani masalah."),
            };
            s.questionChecks = s.outcomes;
            v.append(s);
        }

        {
            Simulation s;
            s.slug = "bagi-tugas";
            s.category = QStringLiteral("Keadilan");
            s.valueName = QStringLiteral("Keadilan");
            s.valueLine = QStringLiteral("Bagian yang sama, kesempatan yang sama.");
            s.title = QStringLiteral("Bagi Tugas, Bukan Beban");
            s.situation = QStringLiteral("Kelompok membagi tugas, tetapi anggota paling sibuk mendapat bagian terbanyak.");
            s.prompt = QStringLiteral(
                "Saat membagi tugas, satu anggota sudah punya dua kegiatan lain minggu ini. "
                "Dua anggota lain punya waktu lebih longgar. Semua ingin nilainya setara.");
            s.illustration = QStringLiteral("tugas");
            s.minutes = 3;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Membagi ulang berdasarkan waktu yang tersedia dan mencatat kontribusi."),
                 QStringLiteral("Semua bagian tertutup, dan kontribusi tercatat sehingga penilaian "
                                "tetap adil."),
                 QStringLiteral("Keadilan bukan berarti jumlah yang sama, tetapi kesempatan yang "
                                "sama untuk berkontribusi."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Memberi bagian terbanyak kepada yang paling sibuk karena ia paling cepat."),
                 QStringLiteral("Pekerjaan mungkin selesai, tetapi anggota itu menanggung beban "
                                "yang tidak sepadan."),
                 QStringLiteral("Kecepatan seseorang bukan alasan untuk memberi lebih banyak "
                                "tanpa bertanya."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Membagi rata tanpa bertanya siapa punya kendala."),
                 QStringLiteral("Pembagian terlihat adil di atas kertas, tetapi bisa gagal "
                                "karena satu orang tidak punya waktu."),
                 QStringLiteral("Kesetaraan angka tidak otomatis menjadi keadilan."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih keadilan yang nyata");
            s.reflectionBody = QStringLiteral(
                "Membagi tugas berdasarkan waktu dan mencatat kontribusi membuat semua "
                "anggota punya kesempatan yang sama untuk berkontribusi.");
            s.outcomes = s.questionChecks = {
                QStringLiteral("Semua bagian punya pemilik yang realistis."),
                QStringLiteral("Kontribusi tercatat, sehingga penilaian tidak bergantung ingatan."),
                QStringLiteral("Kelompok belajar membicarakan beban sebelum menumpuk."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = "antre-itu-menghargai";
            s.category = QStringLiteral("Fasilitas Umum");
            s.valueName = QStringLiteral("Hormat");
            s.valueLine = QStringLiteral("Waktu orang lain ikut kamu jaga.");
            s.title = QStringLiteral("Antre Itu Menghargai");
            s.situation = QStringLiteral("Antrean lift panjang dan satu orang membawa banyak barang.");
            s.prompt = QStringLiteral(
                "Lift kampus penuh saat jam sibuk. Seseorang di depan membutuhkan waktu lebih "
                "lama karena membawa perlengkapan pameran. Kamu sudah menunggu hampir sepuluh menit.");
            s.illustration = QStringLiteral("antre");
            s.minutes = 3;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Membantu menahan pintu dan menunggu giliran dengan sabar."),
                 QStringLiteral("Antrean bergerak lebih cepat karena barang tidak tersangkut. "
                                "Tidak ada yang harus menunggu lebih lama."),
                 QStringLiteral("Membantu satu orang ternyata mempercepat semua orang."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Mengeluh dengan suara keras agar ia bergegas."),
                 QStringLiteral("Ia bertambah panik, barangnya jatuh, dan antrean makin lama."),
                 QStringLiteral("Kemarahan memperlambat apa yang ingin kamu percepat."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Menyalip lewat jalur lain saat ada celah."),
                 QStringLiteral("Kamu sampai lebih cepat, tetapi antrean di belakang kehilangan "
                                "satu giliran."),
                 QStringLiteral("Waktu yang kamu hemat dibayar oleh orang lain."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih menghargai");
            s.reflectionBody = QStringLiteral(
                "Menahan pintu dan menunggu dengan sabar ternyata mempercepat semua orang, "
                "termasuk kamu.");
            s.outcomes = s.questionChecks = {
                QStringLiteral("Antrean tetap bergerak untuk semua orang."),
                QStringLiteral("Orang yang membawa banyak barang tidak kehilangan giliran."),
                QStringLiteral("Kamu menjadi bagian dari solusi, bukan hambatan baru."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = "tertib-di-jalan";
            s.category = QStringLiteral("Berkendara");
            s.valueName = QStringLiteral("Keselamatan");
            s.valueLine = QStringLiteral("Sampai dengan selamat, bukan hanya cepat.");
            s.title = QStringLiteral("Tertib di Jalan, Aman Bersama");
            s.situation = QStringLiteral("Kamu terlambat dan jalan terlihat lengang.");
            s.prompt = QStringLiteral(
                "Kuliah dimulai sepuluh menit lagi. Di depanmu lampu merah menyala dan jalan "
                "tampak sepi. Ada jalan pintas yang melewati jalur sepeda.");
            s.illustration = QStringLiteral("jalan");
            s.minutes = 4;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Berhenti di lampu merah dan memakai rute biasa."),
                 QStringLiteral("Kamu tiba terlambat beberapa menit, tetapi tidak membahayakan "
                                "diri sendiri atau orang lain."),
                 QStringLiteral("Keterlambatan bisa dimaklumi. Kecelakaan tidak bisa dibatalkan."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Menerobos lampu merah karena jalan sepi."),
                 QStringLiteral("Tidak ada yang terjadi kali ini, tetapi keputusan itu bergantung "
                                "pada keberuntungan."),
                 QStringLiteral("Aman karena sepi bukan bukti keputusanmu benar."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Melewati jalur sepeda agar lebih cepat."),
                 QStringLiteral("Kamu menghemat waktu, tetapi pesepeda harus mengubah arah "
                                "mendadak."),
                 QStringLiteral("Ruang yang aman bagi pengguna lain kamu ambil untuk dirimu."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih selamat");
            s.reflectionBody = QStringLiteral(
                "Berhenti di lampu merah membuat perjalanan semua orang bisa diprediksi. "
                "Tiba sedikit lebih lambat jauh lebih baik daripada tidak tiba sama sekali.");
            s.outcomes = s.questionChecks = {
                QStringLiteral("Perjalanan semua orang tetap bisa diprediksi."),
                QStringLiteral("Pesepeda dan pejalan kaki tidak kehilangan ruangnya."),
                QStringLiteral("Kamu membangun kebiasaan yang melindungi dirimu setiap hari."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = "sebelum-menekan-bagikan";
            s.category = QStringLiteral("Kesadaran Moral");
            s.valueName = QStringLiteral("Kebijaksanaan");
            s.valueLine = QStringLiteral("Berpikir sebelum jari bergerak.");
            s.title = QStringLiteral("Sebelum Menekan Bagikan");
            s.situation = QStringLiteral("Video viral memuat wajah teman sekelasmu.");
            s.prompt = QStringLiteral(
                "Sebuah video memperlihatkan teman sekelasmu berdebat dengan pedagang. "
                "Video itu beredar luas dan diminta diteruskan agar \u201Csemua tahu siapa dia\u201D.");
            s.illustration = QStringLiteral("digital");
            s.minutes = 4;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Tidak meneruskan dan memberi tahu temanmu bahwa video itu beredar."),
                 QStringLiteral("Kamu menahan penyebaran lebih jauh dan memberi temanmu kesempatan "
                                "menjelaskan."),
                 QStringLiteral("Satu kali tidak meneruskan bisa menghentikan rantai yang panjang."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Meneruskan ke grup kelas karena semua orang sudah melihatnya."),
                 QStringLiteral("Video menyebar lebih jauh, dan konteksnya makin sulit diluruskan."),
                 QStringLiteral("Sudah viral tidak berarti aman untuk ditambah."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Mengomentari dengan tebakan tentang siapa dia."),
                 QStringLiteral("Tebakan dibaca sebagai fakta oleh orang yang tidak mengenalnya."),
                 QStringLiteral("Komentar menambah informasi yang belum tentu benar."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih menahan");
            s.reflectionBody = QStringLiteral(
                "Dengan tidak meneruskan dan memberi tahu temanmu, kamu menghentikan satu "
                "rantai penyebaran sekaligus membuka ruang untuk penjelasan.");
            s.outcomes = s.questionChecks = {
                QStringLiteral("Rantai penyebaran berhenti di kamu."),
                QStringLiteral("Temanmu dapat menjelaskan versi lengkapnya."),
                QStringLiteral("Kamu menjaga privasi orang lain tanpa harus menghakimi."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = QStringLiteral("kembalian-lebih");
            s.category = QStringLiteral("Kejujuran");
            s.valueName = QStringLiteral("Kejujuran");
            s.valueLine = QStringLiteral("Jujur saat tidak ada yang menghitung.");
            s.title = QStringLiteral("Kembalian yang Lebih");
            s.situation = QStringLiteral("Petugas kantin memberi kembalian lebih banyak dari seharusnya.");
            s.prompt = QStringLiteral(
                "Kamu membeli makanan seharga delapan belas ribu dan menyerahkan uang dua puluh "
                "ribu. Petugas yang sedang melayani banyak orang memberi kembalian lima ribu, "
                "padahal seharusnya dua ribu. Kamu menyadarinya setelah beberapa langkah.");
            s.illustration = QStringLiteral("kantin");
            s.minutes = 3;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Kembali ke kantin dan menyerahkan kelebihan kembalian."),
                 QStringLiteral("Petugas tidak perlu menanggung selisih saat menghitung kas akhir hari."),
                 QStringLiteral("Kejujuran paling jujur terlihat dari hal yang bisa kamu ambil tanpa diketahui."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Membiarkan saja karena petugas yang keliru memberi."),
                 QStringLiteral("Selisih itu akan terasa saat petugas menutup kas dan mencari kekurangannya."),
                 QStringLiteral("Kesalahan orang lain bukan izin untuk mengambil keuntungan."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Menyimpan uang itu lalu memberikannya kepada teman."),
                 QStringLiteral("Kamu berbagi keuntungan yang bukan hakmu, dan teman jadi ikut terlibat."),
                 QStringLiteral("Berbagi hasil kesalahan tidak membuatnya menjadi benar."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih jujur");
            s.reflectionBody = QStringLiteral(
                "Mengembalikan selisih kecil mungkin terasa berlebihan, tetapi petugas tidak "
                "harus menanggung kekurangan yang bukan kesalahannya.");
            s.outcomes = {
                QStringLiteral("Petugas tidak kehilangan uang karena selisih yang tidak disengaja."),
                QStringLiteral("Kamu bisa makan dengan tenang tanpa merasa ada yang perlu disembunyikan."),
                QStringLiteral("Kebiasaan jujur terbentuk dari keputusan kecil seperti ini."),
            };
            s.questionChecks = {
                QStringLiteral("Kelebihan kembalian dikembalikan ke orang yang berhak."),
                QStringLiteral("Tidak ada yang harus menanggung selisih kas di akhir hari."),
                QStringLiteral("Kamu menjaga kejujuran juga saat tidak ada yang melihat."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = QStringLiteral("teman-yang-tidak-hadir");
            s.category = QStringLiteral("Tanggung Jawab");
            s.valueName = QStringLiteral("Kepedulian");
            s.valueLine = QStringLiteral("Tahu kapan harus menggantikan, kapan harus bertanya.");
            s.title = QStringLiteral("Kursi yang Kosong di Kelompok");
            s.situation = QStringLiteral("Satu anggota tidak hadir saat presentasi akan dimulai.");
            s.prompt = QStringLiteral(
                "Tugas kelompok akan dipresentasikan lima menit lagi. Satu anggota belum datang "
                "dan tidak membalas pesan. Bagiannya ada di slide yang belum selesai, sementara "
                "dosen sudah mulai memanggil kelompokmu.");
            s.illustration = QStringLiteral("kelompok");
            s.minutes = 4;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Menghubunginya, lalu membagi bagiannya dan mencatat alasannya."),
                 QStringLiteral("Presentasi tetap berjalan dan tim tahu apa yang terjadi tanpa menebak-nebak."),
                 QStringLiteral("Memimpin berarti mencari tahu dulu sebelum memutuskan apa yang harus dilakukan."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Mengambil alih bagiannya tanpa bertanya dan tanpa kabar."),
                 QStringLiteral("Presentasi selesai, tetapi temanmu tidak tahu ada yang menggantikannya."),
                 QStringLiteral("Bantuan yang tidak dikomunikasikan bisa terasa seperti pengambilalihan."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Membiarkan bagian itu kosong agar dosen melihat ia tidak hadir."),
                 QStringLiteral("Nilai kelompok turun dan konflik muncul tanpa penjelasan yang jelas."),
                 QStringLiteral("Membiarkan masalah terbuka tidak sama dengan menyelesaikannya."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih mencari kabar dulu");
            s.reflectionBody = QStringLiteral(
                "Satu pesan singkat memberi tahu apakah temanmu terjebak macet atau benar-benar "
                "lupa, supaya tim bisa mengambil keputusan yang tepat.");
            s.outcomes = {
                QStringLiteral("Presentasi tetap selesai tepat waktu."),
                QStringLiteral("Tim tahu alasan ketiadaan anggota tanpa harus menebak."),
                QStringLiteral("Teman yang bersangkutan tidak merasa bagiannya diambil diam-diam."),
            };
            s.questionChecks = {
                QStringLiteral("Kabar ditanyakan sebelum keputusan diambil."),
                QStringLiteral("Bagian yang tertinggal tetap dibagi dengan jelas."),
                QStringLiteral("Kepercayaan kelompok terjaga lewat komunikasi."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = QStringLiteral("komentar-di-forum");
            s.category = QStringLiteral("Empati");
            s.valueName = QStringLiteral("Sopan");
            s.valueLine = QStringLiteral("Kata yang tajam tidak perlu jadi yang terakhir.");
            s.title = QStringLiteral("Komentar di Forum Kelas");
            s.situation = QStringLiteral("Jawaban yang keliru di forum langsung disambut ejekan.");
            s.prompt = QStringLiteral(
                "Dosen membuka forum tanya jawab. Seorang teman menjawab dengan keliru, lalu "
                "beberapa komentar muncul dengan nada menertawakan. Kamu tahu jawaban yang benar "
                "dan bisa saja ikut menambahkan komentar.");
            s.illustration = QStringLiteral("digital");
            s.minutes = 3;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Menjawab versi benar dan menjelaskan letak salahnya tanpa ejekan."),
                 QStringLiteral("Forum kembali menjadi tempat belajar, dan temanmu tahu apa yang perlu diperbaiki."),
                 QStringLiteral("Meluruskan dengan sopan membuat orang tetap berani mencoba."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Menambahkan komentar lucu agar suasana terasa ringan."),
                 QStringLiteral("Temanmu makin malu dan orang lain jadi enggan menjawab di forum."),
                 QStringLiteral("Humor yang mengarah pada orang lain mudah berubah menjadi tekanan."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Diam saja karena tidak ingin ikut berkonflik."),
                 QStringLiteral("Jawaban yang salah dibiarkan dan ejekan terus berlanjut di forum."),
                 QStringLiteral("Diam bisa dibaca sebagai persetujuan oleh yang mengejek."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih meluruskan dengan sopan");
            s.reflectionBody = QStringLiteral(
                "Kamu bisa menyampaikan jawaban yang benar sambil menjaga orang yang salah tetap "
                "merasa dihargai. Keduanya bisa berjalan bersama.");
            s.outcomes = {
                QStringLiteral("Jawaban yang benar tersedia untuk semua orang di forum."),
                QStringLiteral("Teman yang keliru tetap berpartisipasi tanpa merasa dipermalukan."),
                QStringLiteral("Suasana diskusi kembali terasa aman."),
            };
            s.questionChecks = {
                QStringLiteral("Kesalahan dijelaskan tanpa menyerang orangnya."),
                QStringLiteral("Orang lain tidak terdorong untuk ikut mengejek."),
                QStringLiteral("Forum tetap menjadi ruang belajar bersama."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = QStringLiteral("ruang-yang-kosong");
            s.category = QStringLiteral("Lingkungan");
            s.valueName = QStringLiteral("Tanggung jawab");
            s.valueLine = QStringLiteral("Satu sakelar sebelum kamu pergi.");
            s.title = QStringLiteral("Ruang yang Sudah Kosong");
            s.situation = QStringLiteral("Kelas selesai, lampu dan kipas masih menyala, kamu orang terakhir.");
            s.prompt = QStringLiteral(
                "Semua teman sudah pulang. Lampu, kipas, dan proyektor masih menyala walaupun "
                "ruangan sudah kosong. Kamu harus segera ke kelas berikutnya dan waktu terasa mepet.");
            s.illustration = QStringLiteral("ruang");
            s.minutes = 3;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Mematikan lampu, kipas, dan proyektor sebelum keluar."),
                 QStringLiteral("Ruangan siap dipakai kelas berikutnya tanpa listrik terbuang."),
                 QStringLiteral("Tiga sakelar butuh waktu beberapa detik, bukan menit."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Membiarkan karena petugas yang akan mematikannya nanti."),
                 QStringLiteral("Listrik terus terpakai sampai ada orang lain yang menyadarinya."),
                 QStringLiteral("Kebiasaan menunggu orang lain membuat semua orang menunggu."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Mematikan lampu saja supaya kamu bisa segera pergi."),
                 QStringLiteral("Kipas dan proyektor tetap berjalan di ruang yang tidak ada orangnya."),
                 QStringLiteral("Setengah kebiasaan baik masih meninggalkan setengah pemborosan."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih mematikan semuanya");
            s.reflectionBody = QStringLiteral(
                "Beberapa detik tambahan sebelum keluar membuat ruangan tidak membuang listrik "
                "dan kelas berikutnya langsung bisa dipakai.");
            s.outcomes = {
                QStringLiteral("Tidak ada listrik yang terbuang di ruang kosong."),
                QStringLiteral("Kelas berikutnya menerima ruangan dalam keadaan siap."),
                QStringLiteral("Kebiasaan ini jadi otomatis bila dilakukan setiap hari."),
            };
            s.questionChecks = {
                QStringLiteral("Semua perangkat dimatikan sebelum pintu dikunci."),
                QStringLiteral("Waktu yang diperlukan jauh lebih singkat dari perkiraan."),
                QStringLiteral("Tidak ada lagi yang harus membereskan setelah kamu pergi."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = QStringLiteral("pinjam-tanpa-izin");
            s.category = QStringLiteral("Hormat");
            s.valueName = QStringLiteral("Hormat");
            s.valueLine = QStringLiteral("Bertanya dulu sebelum mengambil.");
            s.title = QStringLiteral("Jaket yang Dipinjam");
            s.situation = QStringLiteral("Kamu kedinginan dan ingin memakai jaket teman yang sedang pergi.");
            s.prompt = QStringLiteral(
                "Ruang kelas ber-AC dan kamu lupa membawa jaket. Jaket teman tergantung di kursi, "
                "ia sedang ke kantin sebentar. Kamu ingin memakainya sampai ia kembali.");
            s.illustration = QStringLiteral("barang");
            s.minutes = 3;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Mengirim pesan dulu dan menunggu jawaban sebelum memakainya."),
                 QStringLiteral("Temanmu tahu jaketnya dipakai dan tidak kaget saat melihatnya."),
                 QStringLiteral("Izin singkat membuat bantuan terasa nyaman untuk dua pihak."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Memakainya sebentar dan mengembalikan sebelum ia datang."),
                 QStringLiteral("Ia tetap tidak tahu barangnya dipakai, dan kamu tidak bisa bertanya ukurannya."),
                 QStringLiteral("Niat baik tidak menggantikan hak pemilik barang."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Memakainya tanpa bertanya karena ia teman sendiri."),
                 QStringLiteral("Kedekatan justru membuatnya merasa haknya diabaikan."),
                 QStringLiteral("Semakin dekat hubungan, semakin mudah batas terlewat."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih bertanya lebih dulu");
            s.reflectionBody = QStringLiteral(
                "Satu pesan singkat cukup untuk mengubah pinjaman diam-diam menjadi bantuan yang "
                "disetujui. Temanmu tidak akan merasa barangnya diambil tanpa kabar.");
            s.outcomes = {
                QStringLiteral("Jaket dipakai dengan sepengetahuan pemiliknya."),
                QStringLiteral("Temanmu tidak merasa haknya diabaikan."),
                QStringLiteral("Kebiasaan bertanya terbawa ke barang lain di kemudian hari."),
            };
            s.questionChecks = {
                QStringLiteral("Izin diminta sebelum barang disentuh."),
                QStringLiteral("Jawaban ditunggu, bukan diasumsikan."),
                QStringLiteral("Hubungan pertemanan tetap terasa nyaman."),
            };
            v.append(s);
        }

        {
            Simulation s;
            s.slug = QStringLiteral("patungan-kado");
            s.category = QStringLiteral("Keadilan");
            s.valueName = QStringLiteral("Kejujuran");
            s.valueLine = QStringLiteral("Terus terang soal kemampuan sendiri.");
            s.title = QStringLiteral("Patungan Kado yang Tidak Ringan");
            s.situation = QStringLiteral("Kelompok patungan kado, sementara kamu sedang kehabisan uang.");
            s.prompt = QStringLiteral(
                "Teman sekelompok mengajak patungan untuk kado ulang tahun. Jumlahnya cukup besar "
                "untukmu minggu ini, tetapi kamu tidak ingin terlihat pelit. Mereka sudah "
                "menanyakan berapa bagianmu.");
            s.illustration = QStringLiteral("uang");
            s.minutes = 4;
            s.choices = {
                {QStringLiteral("A"),
                 QStringLiteral("Mengatakan bahwa kamu belum bisa ikut lalu menawarkan bantuan lain."),
                 QStringLiteral("Kelompok bisa mengatur ulang patungan dan kamu tetap ikut merayakan."),
                 QStringLiteral("Jujur soal kemampuan sendiri jauh lebih adil daripada memaksakan diri."),
                 true},
                {QStringLiteral("B"),
                 QStringLiteral("Ikut patungan dengan meminjam uang agar terlihat ikut."),
                 QStringLiteral("Kamu membawa utang kecil yang harus dibayar di minggu berikutnya."),
                 QStringLiteral("Terlihat ikut tidak sama dengan benar-benar mampu."),
                 false},
                {QStringLiteral("C"),
                 QStringLiteral("Diam saja dan tidak mengirim uang tanpa penjelasan."),
                 QStringLiteral("Teman menunggu bagianmu dan mulai menebak alasanmu."),
                 QStringLiteral("Tidak menjawab meninggalkan orang lain dalam ketidakpastian."),
                 false},
            };
            s.reflectionLead = QStringLiteral("Kamu memilih terus terang");
            s.reflectionBody = QStringLiteral(
                "Mengaku belum bisa menyetor uang bukan berarti tidak peduli. Menawarkan bantuan "
                "lain membuat kejujuranmu tetap terasa sebagai keikutsertaan.");
            s.outcomes = {
                QStringLiteral("Patungan disesuaikan tanpa ada yang merasa dipaksa."),
                QStringLiteral("Kamu tidak membawa utang yang tidak perlu."),
                QStringLiteral("Teman tahu kondisimu sehingga tidak menebak-nebak."),
            };
            s.questionChecks = {
                QStringLiteral("Keterbatasan disampaikan dengan jelas."),
                QStringLiteral("Bantuan alternatif ditawarkan agar tetap ikut."),
                QStringLiteral("Tidak ada yang menanggung bagianmu diam-diam."),
            };
            v.append(s);
        }

        return v;
    }();
    return list;
}

const Simulation &simulation(const QString &slug)
{
    for (const Simulation &s : simulations())
        if (s.slug == slug)
            return s;
    return simulations().first();
}

const QVector<Challenge> &challenges()
{
    static const QVector<Challenge> list = [] {
        QVector<Challenge> v;
        Challenge c;
        c.title = QStringLiteral("Ucapkan terima kasih kepada petugas kebersihan");
        c.description = QStringLiteral("Sapa dengan senyum dan hargai pekerjaannya.");
        c.reward = 30;
        c.done = 3;
        c.of = 3;
        c.finished = true;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Tersenyum kepada lima orang");
        c.description = QStringLiteral("Beri kontak mata dan senyuman tulus kepada teman di sekitarmu.");
        c.reward = 30;
        c.done = 3;
        c.of = 3;
        c.finished = true;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Beri dukungan pada temanmu");
        c.description = QStringLiteral("Tanyakan kabar dan beri semangat pada temanmu yang sedang berusaha.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Tersenyum kepada orang yang baru kamu temui");
        c.description = QStringLiteral("Sapa dengan kontak mata singkat di koridor kampus.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Menahan pintu untuk orang di belakangmu");
        c.description = QStringLiteral("Biarkan pintu terbuka sampai orang berikutnya sempat mendekat.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Memungut satu sampah di sekitarmu");
        c.description = QStringLiteral("Ambil satu botol atau kertas yang tergeletak dan buang ke tempatnya.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Mengucapkan terima kasih secara spesifik");
        c.description = QStringLiteral("Sebutkan satu hal yang benar-benar kamu hargai hari ini.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Mendengarkan teman tanpa menyela");
        c.description = QStringLiteral("Biarkan ia menyelesaikan ceritanya sebelum kamu menjawab.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Tiba di kelas sepuluh menit lebih awal");
        c.description = QStringLiteral("Siapkan catatan dan duduk sebelum dosen memulai pelajaran.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Merapikan kursi setelah belajar");
        c.description = QStringLiteral("Kembalikan kursi yang kamu geser ke posisi semula.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Mematikan kran saat menyikat gigi");
        c.description = QStringLiteral("Tutup air saat menyabun dan menyikat, buka lagi saat membilas.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Membantu teman mencari barang hilang");
        c.description = QStringLiteral("Luangkan lima menit untuk ikut mencari dan menanyakan terakhir kali dilihat.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Mengirim pesan semangat pada teman");
        c.description = QStringLiteral("Tulis satu kalimat dukungan yang tulus, bukan sekadar sticker.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Antre tanpa menyalip");
        c.description = QStringLiteral("Tetap di urutanmu meski antrean terasa panjang.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Menghapus papan tulis setelah kelas");
        c.description = QStringLiteral("Bersihkan bagian yang sudah tidak dipakai kelas berikutnya.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Membawa tumbler sendiri hari ini");
        c.description = QStringLiteral("Isi ulang botol minum daripada membeli air kemasan.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Menyapa petugas kampus dengan nama");
        c.description = QStringLiteral("Ucapkan salam pada satpam atau petugas kebersihan bila tahu namanya.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Baca ulang satu materi yang sudah selesai");
        c.description = QStringLiteral("Pilih satu materi dengan progres penuh dan ulangi intinya.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Menahan diri dari kabar yang belum jelas");
        c.description = QStringLiteral("Tanyakan sumbernya dulu sebelum meneruskan ke grup.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Memberi ruang di zebra cross");
        c.description = QStringLiteral("Berhenti dan tunggu pejalan kaki sampai ke seberang.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Mencetak hanya yang benar-benar diperlukan");
        c.description = QStringLiteral("Hitung jumlah yang hadir sebelum mengambil kertas dari printer.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Menyapa teman yang belum pernah diajak bicara");
        c.description = QStringLiteral("Kenalkan diri dan tanyakan satu hal sederhana di sela kelas.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Menutup jendela saat ruang ditinggal");
        c.description = QStringLiteral("Pastikan jendela dan pintu tertutup sebelum kamu keluar.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Membuang sampah ke tempat yang tepat");
        c.description = QStringLiteral("Jangan tinggalkan bungkus di bawah meja atau pojok tangga.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Minta maaf karena terlambat");
        c.description = QStringLiteral("Sampaikan penyesalan singkat saat masuk dan lanjutkan dengan tenang.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Berbagi catatan dengan izin");
        c.description = QStringLiteral("Tanyakan dulu sebelum memperlihatkan catatanmu kepada teman.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Menanggapi ide tanpa merendahkan");
        c.description = QStringLiteral("Berikan alasan pada pendapat yang kamu sanggah, bukan label.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Mematikan lampu di ruang kosong");
        c.description = QStringLiteral("Cek sakelar terakhir sebelum meninggalkan ruangan.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Tidak memarkir di jalur sepeda");
        c.description = QStringLiteral("Parkir di tempat yang disediakan agar pesepeda tetap leluasa.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        c = Challenge();
        c.title = QStringLiteral("Menjaga nada pesan tetap ramah");
        c.description = QStringLiteral("Baca ulang chat sebelum mengirim agar tidak terdengar kasar.");
        c.reward = 30;
        c.done = 0;
        c.of = 1;
        c.finished = false;
        v.append(c);

        return v;
    }();
    return list;
}

const QVector<Achievement> &achievements()
{
    static const QVector<Achievement> list = [] {
        QVector<Achievement> v;
        Achievement a;
        a.title = QStringLiteral("Jujur Sejati");
        a.description = QStringLiteral("Selesaikan simulasi integritas.");
        a.note = QStringLiteral("Terbuka · 1 Des 2026");
        a.unlocked = true;
        v.append(a);

        a = Achievement();
        a.title = QStringLiteral("Penolong Sesama");
        a.description = QStringLiteral("Selesaikan 5 misi kepedulian.");
        a.note = QStringLiteral("Terbuka · 30 Nov 2026");
        a.unlocked = true;
        v.append(a);

        a = Achievement();
        a.title = QStringLiteral("Sahabat Literasi");
        a.description = QStringLiteral("Baca 6 materi sampai selesai.");
        a.note = QStringLiteral("Terbuka · 28 Nov 2026");
        a.unlocked = true;
        v.append(a);

        a = Achievement();
        a.title = QStringLiteral("Peduli Lingkungan");
        a.description = QStringLiteral("Jaga kebiasaan ramah lingkungan selama seminggu.");
        a.note = QStringLiteral("Terbuka · 26 Nov 2026");
        a.unlocked = true;
        v.append(a);

        a = Achievement();
        a.title = QStringLiteral("Konsisten Berbuat Baik");
        a.description = QStringLiteral("Jaga streak selama 30 hari.");
        a.note = QStringLiteral("Terkunci · 7/30 hari");
        a.unlocked = false;
        v.append(a);

        a = Achievement();
        a.title = QStringLiteral("Pembelajar Sepanjang Hayat");
        a.description = QStringLiteral("Selesaikan semua kategori materi.");
        a.note = QStringLiteral("Terkunci · 2/6 kategori");
        a.unlocked = false;
        v.append(a);

        a = Achievement();
        a.title = QStringLiteral("Suara yang Menenangkan");
        a.description = QStringLiteral("Selesaikan simulasi konflik tanpa memilih jalan pintas.");
        a.note = QStringLiteral("Terkunci");
        a.unlocked = false;
        v.append(a);

        a = Achievement();
        a.title = QStringLiteral("Jejak Kecil, Dampak Besar");
        a.description = QStringLiteral("Kumpulkan 10 tantangan harian.");
        a.note = QStringLiteral("Terkunci · 5/10 tantangan");
        a.unlocked = false;
        v.append(a);

        a = Achievement();
        a.title = QStringLiteral("Teman yang Diandalkan");
        a.description = QStringLiteral("Bantu tiga teman menyelesaikan materinya.");
        a.note = QStringLiteral("Terkunci");
        a.secret = true;
        a.unlocked = false;
        v.append(a);

        return v;
    }();
    return list;
}

const QVector<LeaderRow> &leaders()
{
    static const QVector<LeaderRow> list = [] {
        QVector<LeaderRow> v;
        v.append({1, QStringLiteral("Aditya Putra"), 2450, QStringLiteral("Level 6 · Penggerak"), false});
        v.append({2, QStringLiteral("Salsabila Putri"), 2320, QStringLiteral("Level 6 · Penggerak"), false});
        v.append({3, QStringLiteral("Rizky Pratama"), 2160, QStringLiteral("Level 5 · Pembelajar"), false});
        v.append({4, QStringLiteral("Dewi Lestari"), 1980, QStringLiteral("Level 5 · Pembelajar"), false});
        v.append({5, QStringLiteral("Farhan Akbar"), 1640, QStringLiteral("Level 4 · Pembelajar"), false});
        v.append({6, QStringLiteral("Nadia Rahma"), 1520, QStringLiteral("Level 4 · Pembelajar"), false});
        v.append({7, QStringLiteral("Bagas Saputra"), 1400, QStringLiteral("Level 4 · Pembelajar"), false});
        v.append({8, QStringLiteral("Dinda"), 1330, QStringLiteral("Level 4 · Pembelajar"), true});
        v.append({9, QStringLiteral("Yusuf Hamid"), 1290, QStringLiteral("Level 3 · Penjelajah"), false});
        v.append({10, QStringLiteral("Alya Nabila"), 1210, QStringLiteral("Level 3 · Penjelajah"), false});
        return v;
    }();
    return list;
}

}  // namespace Data