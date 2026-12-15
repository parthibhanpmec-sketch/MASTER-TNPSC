<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=5.0" />
  <meta name="theme-color" content="#1e1b4b" />
  <meta name="mobile-web-app-capable" content="yes" />
  <meta name="apple-mobile-web-app-capable" content="yes" />
  <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent" />
  <meta name="apple-mobile-web-app-title" content="MASTER TNPSC" />
  <title>MASTER TNPSC — Royal AI Exam & Mock Test Portal</title>
  <!-- Dynamic Chrome PWA Manifest for "Install App / Add to Home Screen" -->
  <script>
    (function () {
      try {
        const manifest = {
          name: "MASTER TNPSC — AI Exam & Mock Test Portal",
          short_name: "MASTER TNPSC",
          start_url: "./",
          display: "standalone",
          background_color: "#1e1b4b",
          theme_color: "#1e1b4b",
          icons: [
            {
              src: "data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Crect width='100' height='100' rx='22' fill='%231e1b4b'/%3E%3Ctext x='50' y='68' font-size='56' text-anchor='middle'%3E%F0%9F%91%91%3C/text%3E%3C/svg%3E",
              sizes: "192x192",
              type: "image/svg+xml"
            }
          ]
        };
        const blob = new Blob([JSON.stringify(manifest)], { type: "application/manifest+json" });
        const link = document.createElement("link");
        link.rel = "manifest";
        link.href = URL.createObjectURL(blob);
        document.head.appendChild(link);
      } catch (_) {}
    })();
  </script>
  <!-- Tailwind CSS CDN -->
  <script src="https://cdn.tailwindcss.com"></script>
  <!-- Google Fonts: Inter & Noto Sans Tamil -->
  <link rel="preconnect" href="https://fonts.googleapis.com" />
  <link rel="preconnect" href="https://fonts.gstatic.com" crossorigin />
  <link href="https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600;700;800;900&family=Noto+Sans+Tamil:wght@400;600;700;800&display=swap" rel="stylesheet" />
  <!-- PDF.js for Client-Side PDF Study Material Extraction -->
  <script src="https://cdnjs.cloudflare.com/ajax/libs/pdf.js/3.11.174/pdf.min.js"></script>
  <script>
    if (window.pdfjsLib) {
      window.pdfjsLib.GlobalWorkerOptions.workerSrc =
        'https://cdnjs.cloudflare.com/ajax/libs/pdf.js/3.11.174/pdf.worker.min.js';
    }
  </script>
  <style>
    body {
      font-family: 'Inter', 'Noto Sans Tamil', sans-serif;
    }
    .custom-scrollbar::-webkit-scrollbar {
      width: 6px;
      height: 6px;
    }
    .custom-scrollbar::-webkit-scrollbar-track {
      background: #f1f5f9;
      border-radius: 9999px;
    }
    .custom-scrollbar::-webkit-scrollbar-thumb {
      background: #cbd5e1;
      border-radius: 9999px;
    }
    .custom-scrollbar::-webkit-scrollbar-thumb:hover {
      background: #94a3b8;
    }
  </style>
</head>
<body class="bg-slate-50 text-slate-800 antialiased selection:bg-amber-300 selection:text-indigo-950">
  <div id="app"></div>

  <script type="module">
    import { initializeApp } from "https://www.gstatic.com/firebasejs/11.6.1/firebase-app.js";
    import { getAuth, signInAnonymously, signInWithCustomToken, onAuthStateChanged } from "https://www.gstatic.com/firebasejs/11.6.1/firebase-auth.js";
    import {
      getFirestore, doc, getDoc, setDoc, addDoc, updateDoc, deleteDoc,
      onSnapshot, collection
    } from "https://www.gstatic.com/firebasejs/11.6.1/firebase-firestore.js";

    // =========================================================================
    // 1. MASTER CONFIGURATION, EMBEDDED KEYS & FIXED ADMIN CREDENTIALS
    // =========================================================================
    const MASTER_ADMIN_EMAIL = 'parthibhanpmec@gmail.com';
    const MASTER_ADMIN_PASSWORD = 'Partha@30';

    const EMBEDDED_FIREBASE_CONFIG = null;
    const EMBEDDED_GEMINI_API_KEY = "AQ.Ab8RN6IUgxTn_ZSRlG5k0nxCdCrXc5NTnmEk4O5wV1QdDasg9w";
    const EMBEDDED_GEMINI_MODEL = "gemini-2.5-flash";

    // =========================================================================
    // 2. SCERT TAMIL NADU CURRICULUM & STARTER SAMPLE TEST DATA
    // =========================================================================
    const SCERT_DATA = {
      "Class 10": {
        "Social Science": [
          "Lesson 1: Outbreak of World War I and Its Aftermath (முதல் உலகப்போரின் வெடிப்பும் அதன் பின்விளைவுகளும்)",
          "Lesson 2: The World between two World Wars (இரு உலகப்போர்களுக்கு இடையில் உலகம்)",
          "Lesson 3: World War II (இரண்டாம் உலகப்போர்)",
          "Lesson 4: The World after World War II (இரண்டாம் உலகப்போருக்குப் பிந்தைய உலகம்)",
          "Lesson 5: Social and Religious Reform Movements in the 19th Century (19ஆம் நூற்றாண்டில் சமூக, சமய சீர்திருத்த இயக்கங்கள்)",
          "Lesson 6: Early Revolts against British Rule in Tamil Nadu (ஆங்கிலேய ஆட்சிக்கு எதிராக தமிழகத்தில் நிகழ்ந்த தொடக்ககால கிளர்ச்சிகள்)",
          "Lesson 7: Anti-Colonial Movements and the Birth of Nationalism (காலனியத்துக்கு எதிரான இயக்கங்களும் தேசியத்தின் தோற்றமும்)",
          "Lesson 8: Nationalism: Gandhian Phase (தேசியம்: காந்திய காலகட்டம்)",
          "Lesson 9: Freedom Struggle in Tamil Nadu (தமிழ்நாட்டில் விடுதலைப் போராட்டம்)",
          "Lesson 10: Social Transformation in Tamil Nadu (தமிழ்நாட்டில் சமூக மாற்றங்கள்)",
          "Civics 1: Indian Constitution (இந்திய அரசியலமைப்பு)",
          "Civics 2: Central Government (நடுவண் அரசு)",
          "Civics 3: State Government (மாநில அரசு)"
        ],
        "Science": [
          "Lesson 1: Laws of Motion (இயக்க விதிகள்)",
          "Lesson 7: Atoms and Molecules (அணுக்களும் மூலக்கூறுகளும்)",
          "Lesson 12: Plant Anatomy and Plant Physiology (தாவர உள்ளமைப்பியல் மற்றும் தாவர செயலியல்)",
          "Lesson 18: Heredity (மரபியல்)"
        ]
      },
      "Class 9": {
        "Social Science": [
          "Lesson 1: Evolution of Humans and Society (மனிதப் பரிணாம வளர்ச்சியும் சமூகமும்)",
          "Lesson 2: Ancient Civilisations (பண்டைய நாகரிகங்கள்)",
          "Lesson 3: Early Tamil Society and Culture (தொடக்ககாலத் தமிழ் சமூகமும் பண்பாடும்)",
          "Civics 1: Forms of Government and Democracy (அரசாங்க அமைப்புகள் மற்றும் மக்களாட்சி)"
        ]
      },
      "Class 8": {
        "Social Science": [
          "Lesson 1: Advent of the Europeans (ஐரோப்பியர்களின் வருகை)",
          "Lesson 4: People's Revolt (மக்கள் புரட்சி)",
          "Lesson 5: Educational Development in India (இந்தியாவில் கல்வி வளர்ச்சி)"
        ]
      },
      "Class 7": {
        "Social Science": [
          "Term 1 - Lesson 2: Emergence of New Kingdoms in North India",
          "Term 1 - Lesson 3: Emergence of New Kingdoms in South India: Later Cholas and Pandyas"
        ]
      },
      "Class 6": {
        "Social Science": [
          "Term 1 - Lesson 3: Indus Civilisation (சிந்து வெளி நாகரிகம்)",
          "Term 1 - Lesson 4: Ancient Cities of Tamilagam (தமிழ்நாட்டின் பண்டைய நகரங்கள்)",
          "Term 3 - Lesson 1: Society and Culture in Ancient Tamizhagam: The Sangam Age"
        ]
      },
      "Class 11": {
        "Polity & History": [
          "History Lesson 1: Early India: From the Beginnings to the Indus Civilisation",
          "History Lesson 11: Later Cholas and Pandyas",
          "Polity Lesson 1: Introduction to Political Science",
          "Polity Lesson 3: Basic Concepts of Political Science - Sovereignty & Liberty"
        ]
      },
      "Class 12": {
        "History & Polity": [
          "History Lesson 1: Rise of Nationalism in India",
          "History Lesson 2: Rise of Extremism and Swadeshi Movement",
          "Polity Lesson 1: Constitution of India",
          "Polity Lesson 2: Legislature & Executive"
        ]
      }
    };

    const SAMPLE_QUESTIONS_10TH_L5 = [
      {
        id: "q1",
        questionTa: "கூற்று (A): இராஜாராம் மோகன் ராய் 1828 ஆம் ஆண்டு பிரம்ம சமாஜத்தை நிறுவினார்.\nகாரணம் (R): உருவ வழிபாட்டையும், அர்த்தமற்ற சமயச் சடங்குகளையும் அவர் எதிர்த்தார்.",
        questionEn: "Assertion (A): Raja Rammohan Roy founded the Brahmo Samaj in 1828.\nReason (R): He opposed idolatry and meaningless religious rituals.",
        optionsTa: [
          "(A) மற்றும் (R) இரண்டும் சரி, ஆனால் (R) என்பது (A)-விற்கு சரியான விளக்கமல்ல",
          "(A) மற்றும் (R) இரண்டும் சரி, மேலும் (R) என்பது (A)-விற்கு சரியான விளக்கமாகும்",
          "(A) சரி ஆனால் (R) தவறு",
          "(A) தவறு ஆனால் (R) சரி"
        ],
        optionsEn: [
          "Both (A) and (R) are true, but (R) is not the correct explanation of (A)",
          "Both (A) and (R) are true, and (R) is the correct explanation of (A)",
          "(A) is true, but (R) is false",
          "(A) is false, but (R) is true"
        ],
        correctIndex: 1,
        explanationTa: "இராஜாராம் மோகன் ராய் ஒரு கடவுள் கோட்பாட்டை ஆதரித்து 1828 ஆகஸ்ட் 20 அன்று கல்கத்தாவில் பிரம்ம சமாஜத்தை நிறுவினார்.",
        explanationEn: "Raja Rammohan Roy advocated monotheism and founded the Brahmo Samaj in Calcutta on August 20, 1828."
      },
      {
        id: "q2",
        questionTa: "பொருத்துக:\n1. சத்தியார்த்த பிரகாஷ் - (a) ஜோதிராவ் பூலே\n2. குலாம்கிரி - (b) தயானந்த சரஸ்வதி\n3. சமரச வேத சன்மார்க்க சங்கம் - (c) அயோத்திதாசர்\n4. அத்வைதானந்தா சபா - (d) இராமலிங்க அடிகள்",
        questionEn: "Match the following:\n1. Satyarthaprakash - (a) Jyotiba Phule\n2. Gulamgiri - (b) Dayanand Saraswati\n3. Samarasa Vedha Sanmarga Sangam - (c) Iyothee Thassar\n4. Advaidananda Sabha - (d) Ramalinga Adigal",
        optionsTa: [
          "1-(a), 2-(b), 3-(c), 4-(d)",
          "1-(b), 2-(d), 3-(a), 4-(c)",
          "1-(b), 2-(a), 3-(d), 4-(c)",
          "1-(c), 2-(a), 3-(d), 4-(b)"
        ],
        optionsEn: [
          "1-(a), 2-(b), 3-(c), 4-(d)",
          "1-(b), 2-(d), 3-(a), 4-(c)",
          "1-(b), 2-(a), 3-(d), 4-(c)",
          "1-(c), 2-(a), 3-(d), 4-(b)"
        ],
        correctIndex: 2,
        explanationTa: "சத்தியார்த்த பிரகாஷ் - தயானந்த சரஸ்வதி; குலாம்கிரி - ஜோதிராவ் பூலே; சமரச வேத சன்மார்க்க சங்கம் - வள்ளலார்; அத்வைதானந்தா சபா - பண்டிதர் அயோத்திதாசர்.",
        explanationEn: "Satyarthaprakash by Dayanand Saraswati; Gulamgiri by Jyotiba Phule; Samarasa Vedha Sanmarga Sangam by Vallalar; Advaidananda Sabha by Pandit Iyothee Thassar."
      },
      {
        id: "q3",
        questionTa: "1829-ஆம் ஆண்டு சதி (உடன்கட்டை ஏறுதல்) ஒழிப்புச் சட்டத்தை இயற்றிய தலைமை ஆளுநர் யார்?",
        questionEn: "Which Governor-General enacted the Abolition of Sati Act in 1829?",
        optionsTa: ["லார்டு டல்ஹௌசி", "லார்டு வில்லியம் பெண்டிங்", "லார்டு கானிங்", "லார்டு ரிப்பன்"],
        optionsEn: ["Lord Dalhousie", "Lord William Bentinck", "Lord Canning", "Lord Ripon"],
        correctIndex: 1,
        explanationTa: "இராஜாராம் மோகன் ராயின் முயற்சியால் தலைமை ஆளுநர் லார்டு வில்லியம் பெண்டிங் 1829-ல் சதி ஒழிப்புச் சட்டத்தை இயற்றினார்.",
        explanationEn: "Governor-General Lord William Bentinck passed Regulation XVII on December 4, 1829, abolishing Sati."
      },
      {
        id: "q4",
        questionTa: "வைகுண்ட சுவாமிகள் (முத்துக்குட்டி) குறித்த கீழ்க்கண்ட கூற்றுகளில் எவை சரியானவை?\n1. இவர் கன்னியாகுமரிக்கு அருகிலுள்ள சாமிதோப்பில் பிறந்தார்.\n2. ஆங்கிலேய ஆட்சியையும் திருவிதாங்கூர் அரசரின் ஆட்சியையும் முறையே 'வெள்ளைப் பிசாசுகளின் ஆட்சி' என்றும் 'கருப்புப் பிசாசுகளின் ஆட்சி' என்றும் விமர்சித்தார்.\n3. 'அகிலத்திரட்டு' இவரது கருத்துக்களைத் தொகுத்த நூலாகும்.",
        questionEn: "Which of the following statements about Vaikunda Swamigal (Muthukutty) are correct?\n1. He was born at Samithoppu near Kanyakumari.\n2. He criticized British rule and the rule of the Raja of Travancore as the 'rule of White devils' and 'rule of Black devils' respectively.\n3. 'Akilathirattu' is the text that compiled his ideas.",
        optionsTa: [
          "1 மற்றும் 2 மட்டும்",
          "2 மற்றும் 3 மட்டும்",
          "1 மற்றும் 3 மட்டும்",
          "1, 2 மற்றும் 3 அனைத்தும் சரி"
        ],
        optionsEn: [
          "1 and 2 only",
          "2 and 3 only",
          "1 and 3 only",
          "All 1, 2 and 3 are correct"
        ],
        correctIndex: 3,
        explanationTa: "வைகுண்ட சுவாமிகள் (1809–1851) சமத்துவ சமாஜத்தை நிறுவினார். மேற்கண்ட மூன்று கூற்றுகளும் சரியானவை.",
        explanationEn: "Vaikunda Swamigal (1809–1851) founded Samathuva Samajam. All three statements are completely accurate."
      },
      {
        id: "q5",
        questionTa: "1893-ஆம் ஆண்டு சிகாகோவில் நடைபெற்ற உலக சமய மாநாட்டில் இந்து சமயம் குறித்தும் பக்தி மார்க்கத் தத்துவம் குறித்தும் சொற்பொழிவாற்றியவர் யார்?",
        questionEn: "Who addressed the World Parliament of Religions in Chicago in 1893 on Hinduism and the philosophy of Bhakti?",
        optionsTa: [
          "இராமகிருஷ்ண பரமஹம்சர்",
          "கேசவ் சந்திர சென்",
          "ஆத்மாராம் பாண்டுரங்",
          "சுவாமி விவேகானந்தர்"
        ],
        optionsEn: [
          "Ramakrishna Paramahamsa",
          "Keshab Chandra Sen",
          "Atmaram Pandurang",
          "Swami Vivekananda"
        ],
        correctIndex: 3,
        explanationTa: "சுவாமி விவேகானந்தர் (நரேந்திரநாத் தத்தா) 1893 சிகாகோ உலக சமய மாநாட்டில் உரையாற்றினார்.",
        explanationEn: "Swami Vivekananda delivered his historic speech at the World Parliament of Religions in Chicago in 1893."
      }
    ];

    const DEFAULT_FOLDERS = [
      { id: 'folder_10th_social', name: 'SCERT 10th Social Science (சமூக அறிவியல்)', description: 'Samacheer Kalvi Class 10 Unit-wise Tests', createdAt: 1700000001000 },
      { id: 'folder_group4_full', name: 'TNPSC Group 4 & VAO Full Mocks', description: 'General Tamil, General Studies & Aptitude 200-Question Full Tests', createdAt: 1700000002000 },
      { id: 'folder_polity_unit8', name: 'Indian Polity & Unit 8 / Unit 9', description: 'Constitution, Thirukkural & Development Administration', createdAt: 1700000003000 }
    ];

    const DEFAULT_TESTS = [
      {
        id: 'seed_10th_social_l5',
        title: 'SCERT 10th Social - Lesson 5: 19th Century Reform Movements',
        topic: '10th Social Science - Lesson 5 (19ஆம் நூற்றாண்டில் சமூக, சமய சீர்திருத்த இயக்கங்கள்)',
        examTarget: 'Group 2 / 2A & Group 4',
        languageMode: 'bilingual',
        durationMinutes: 15,
        status: 'folder',
        folderId: 'folder_10th_social',
        questions: SAMPLE_QUESTIONS_10TH_L5,
        createdBy: 'MASTER TNPSC Board',
        createdAt: 1700000004000
      },
      {
        id: 'seed_live_mock',
        title: 'LIVE Grand Test: 10th Social Lesson 5 & Reformers Special',
        topic: 'SCERT 10th Social Lesson 5 Bilingual Live Exam',
        examTarget: 'Group 4 / VAO',
        languageMode: 'bilingual',
        durationMinutes: 20,
        status: 'live',
        folderId: 'folder_10th_social',
        questions: SAMPLE_QUESTIONS_10TH_L5,
        createdBy: 'Parthibhan (Chief Admin)',
        createdAt: 1700000005000
      }
    ];

    // =========================================================================
    // 3. APPLICATION STATE & STORAGE ENGINE (PERSISTENT ACROSS DESKTOP/MOBILE)
    // =========================================================================
    const STORE_KEY = 'master_tnpsc_netlify_store_v4';
    const SESSION_KEY = 'master_tnpsc_active_session_v4';

    function safeReadStorage(key) {
      try {
        const ls = window.localStorage ? window.localStorage.getItem(key) : null;
        if (ls) return JSON.parse(ls);
      } catch (_) {}
      try {
        const ss = window.sessionStorage ? window.sessionStorage.getItem(key) : null;
        if (ss) return JSON.parse(ss);
      } catch (_) {}
      try {
        if (window.name && window.name.includes(key + '::')) {
          const part = window.name.split(key + '::')[1]?.split('||END||')[0];
          if (part) return JSON.parse(part);
        }
      } catch (_) {}
      return null;
    }

    function safeWriteStorage(key, valueObj) {
      const json = JSON.stringify(valueObj);
      try {
        if (window.localStorage) window.localStorage.setItem(key, json);
      } catch (_) {}
      try {
        if (window.sessionStorage) window.sessionStorage.setItem(key, json);
      } catch (_) {}
      try {
        const cleaned = (window.name || '').replace(new RegExp(key + '::.*?\\|\\|END\\|\\|'), '');
        window.name = cleaned + key + '::' + json + '||END||';
      } catch (_) {}
    }

    function loadInitialStore() {
      const saved = safeReadStorage(STORE_KEY);
      if (saved && Array.isArray(saved.folders)) {
        if (!saved.geminiApiKey && EMBEDDED_GEMINI_API_KEY) saved.geminiApiKey = EMBEDDED_GEMINI_API_KEY;
        if (!saved.geminiModel && EMBEDDED_GEMINI_MODEL) saved.geminiModel = EMBEDDED_GEMINI_MODEL;
        return saved;
      }
      return {
        geminiApiKey: EMBEDDED_GEMINI_API_KEY || '',
        geminiModel: EMBEDDED_GEMINI_MODEL || 'gemini-2.5-flash',
        geminiVerifiedStatus: EMBEDDED_GEMINI_API_KEY ? 'Pre-configured' : '',
        firebaseConfigStr: EMBEDDED_FIREBASE_CONFIG ? JSON.stringify(EMBEDDED_FIREBASE_CONFIG) : '',
        settings: {
          announcement: "Welcome to MASTER TNPSC! New SCERT 10th Social Science & Group 4 Live Tests are active.",
          allowRegistration: true,
          allowStudentAIPractice: true,
          maintenanceMode: false
        },
        folders: [...DEFAULT_FOLDERS],
        tests: [...DEFAULT_TESTS],
        attempts: [],
        users: [
          {
            id: 'parthibhanpmec_gmail_com',
            email: MASTER_ADMIN_EMAIL,
            password: MASTER_ADMIN_PASSWORD,
            fullName: 'Parthibhan (Chief Admin)',
            targetExam: 'All TNPSC Groups',
            preferredLanguage: 'bilingual',
            role: 'admin',
            joinedAt: 1700000000000
          }
        ]
      };
    }

    const store = loadInitialStore();
    function persistStore() {
      safeWriteStorage(STORE_KEY, store);
    }

    // Restore logged-in user & navigation state so switching Desktop <-> Mobile site NEVER logs out
    const savedSession = safeReadStorage(SESSION_KEY) || {};

    const ui = {
      currentUser: savedSession.currentUser || null,
      authMode: savedSession.authMode || 'login',
      authError: '',
      activeTab: savedSession.activeTab || 'dashboard',
      selectedFolderId: savedSession.selectedFolderId || store.folders[0]?.id || 'folder_10th_social',
      aiSourceTab: 'scert',
      aiClass: 'Class 10',
      aiSubject: 'Social Science',
      aiLesson: SCERT_DATA['Class 10']['Social Science'][4],
      aiCustomTopic: '',
      aiPdfName: '',
      aiPdfText: '',
      aiLangMode: 'bilingual',
      aiQuestionCount: 10,
      aiExamTarget: 'Group 4 / VAO',
      aiTestTitle: '',
      aiDuration: 20,
      aiFolderId: store.folders[0]?.id || 'folder_10th_social',
      aiGenerating: false,
      aiProgress: { current: 0, total: 0 },
      aiGeneratedQuestions: [],
      editingTestId: null,
      editingQuestionsDraft: [],
      activeExam: null,
      examCurrentIdx: 0,
      examAnswers: {},
      examMarked: {},
      examLang: 'bilingual',
      examSecondsLeft: 900,
      examTimerHandle: null,
      examStartedAt: 0,
      reviewAttempt: null,
      toast: null
    };

    function persistSessionState() {
      safeWriteStorage(SESSION_KEY, {
        currentUser: ui.currentUser,
        authMode: ui.authMode,
        activeTab: ui.activeTab,
        selectedFolderId: ui.selectedFolderId
      });
    }

    // Chrome / Mobile Browser History Navigation (Back & Forward Button Support)
    function pushNavState(replace = false) {
      persistSessionState();
      const snapshot = {
        loggedIn: Boolean(ui.currentUser),
        authMode: ui.authMode,
        activeTab: ui.activeTab,
        selectedFolderId: ui.selectedFolderId,
        activeExamId: ui.activeExam ? ui.activeExam.id : null,
        reviewAttemptId: ui.reviewAttempt ? ui.reviewAttempt.id : null,
        editingTestId: ui.editingTestId || null
      };
      const hashUrl = !ui.currentUser
        ? `#${ui.authMode}`
        : ui.activeExam
        ? `#exam/${ui.activeExam.id}`
        : ui.reviewAttempt
        ? `#scorecard/${ui.reviewAttempt.id}`
        : `#${ui.activeTab}`;

      try {
        if (replace) {
          window.history.replaceState(snapshot, '', hashUrl);
        } else {
          window.history.pushState(snapshot, '', hashUrl);
        }
      } catch (_) {}
    }

    window.addEventListener('popstate', (event) => {
      const st = event.state;
      if (!st) {
        if (ui.editingTestId) {
          ui.editingTestId = null;
          render();
          return;
        }
        if (ui.activeExam) {
          if (ui.examTimerHandle) clearInterval(ui.examTimerHandle);
          ui.activeExam = null;
          render();
          return;
        }
        if (ui.reviewAttempt) {
          ui.reviewAttempt = null;
          render();
          return;
        }
        if (ui.currentUser && ui.activeTab !== 'dashboard') {
          ui.activeTab = 'dashboard';
          persistSessionState();
          render();
        }
        return;
      }

      if (!st.loggedIn) {
        if (ui.examTimerHandle) clearInterval(ui.examTimerHandle);
        ui.activeExam = null;
        ui.reviewAttempt = null;
        ui.editingTestId = null;
        ui.authMode = st.authMode || 'login';
        render();
        return;
      }

      if (ui.examTimerHandle && !st.activeExamId) {
        clearInterval(ui.examTimerHandle);
      }
      ui.editingTestId = st.editingTestId || null;
      ui.activeExam = st.activeExamId ? (store.tests.find((t) => t.id === st.activeExamId) || null) : null;
      ui.reviewAttempt = st.reviewAttemptId ? (store.attempts.find((a) => a.id === st.reviewAttemptId) || null) : null;
      ui.activeTab = st.activeTab || 'dashboard';
      if (st.selectedFolderId) ui.selectedFolderId = st.selectedFolderId;
      persistSessionState();
      render();
    });

    function refreshCurrentUserFromStore() {
      if (!ui.currentUser) return;
      const latest = store.users.find((u) => u.email === ui.currentUser.email);
      if (latest) {
        ui.currentUser = latest;
        persistSessionState();
      }
    }

    function showToast(msg, type = 'success') {
      ui.toast = { msg, type };
      render();
      setTimeout(() => {
        if (ui.toast && ui.toast.msg === msg) {
          ui.toast = null;
          render();
        }
      }, 4000);
    }

    function escapeHtml(str) {
      if (str === null || str === undefined) return '';
      return String(str)
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;')
        .replace(/"/g, '&quot;')
        .replace(/'/g, '&#39;');
    }

    // =========================================================================
    // 4. REAL-TIME FIRESTORE CLOUD SYNC (WITH 200-QUESTION CHUNKING)
    // =========================================================================
    let db = null;
    let fbReady = false;
    let lastLiveSyncTime = null;
    let rawCloudTests = [];
    let cloudChunksMap = {};
    const appId = typeof __app_id !== 'undefined' ? __app_id : 'master-tnpsc-live-v1';

    function rebuildMergedCloudTests() {
      if (rawCloudTests.length === 0) return;
      store.tests = rawCloudTests
        .map((t) => {
          if (!t.chunkCount || t.chunkCount <= 1) return t;
          let fullQs = [...(t.questions || [])];
          for (let i = 1; i < t.chunkCount; i++) {
            const cKey = `${t.id}_chunk_${i}`;
            if (cloudChunksMap[cKey]) {
              fullQs = fullQs.concat(cloudChunksMap[cKey]);
            }
          }
          return { ...t, questions: fullQs };
        })
        .sort((a, b) => (b.createdAt || 0) - (a.createdAt || 0));

      if (ui.activeExam) {
        const liveUpdatedExam = store.tests.find((x) => x.id === ui.activeExam.id);
        if (liveUpdatedExam) {
          ui.activeExam = liveUpdatedExam;
        }
      }
      persistStore();
      render();
    }

    async function syncDocToCloud(colName, docId, payload) {
      if (!db || !fbReady) return;
      try {
        await setDoc(doc(db, 'artifacts', appId, 'public', 'data', colName, docId), {
          ...payload,
          updatedAt: Date.now()
        }, { merge: true });
      } catch (err) {
        console.warn("Cloud sync error:", err.message);
      }
    }

    async function syncTestToCloudLive(testObj) {
      if (!db || !fbReady) return;
      const allQs = Array.isArray(testObj.questions) ? testObj.questions : [];
      const CHUNK_SIZE = 75;
      const chunks = [];
      for (let i = 0; i < allQs.length; i += CHUNK_SIZE) {
        chunks.push(allQs.slice(i, i + CHUNK_SIZE));
      }

      for (let cIdx = 1; cIdx < chunks.length; cIdx++) {
        const chunkDocId = `${testObj.id}_chunk_${cIdx}`;
        await setDoc(doc(db, 'artifacts', appId, 'public', 'data', 'test_chunks', chunkDocId), {
          testId: testObj.id,
          chunkIndex: cIdx,
          questions: chunks[cIdx],
          updatedAt: Date.now()
        });
      }

      for (let stale = chunks.length; stale <= 4; stale++) {
        try {
          await deleteDoc(doc(db, 'artifacts', appId, 'public', 'data', 'test_chunks', `${testObj.id}_chunk_${stale}`));
        } catch (_) {}
      }

      await setDoc(doc(db, 'artifacts', appId, 'public', 'data', 'tests', testObj.id), {
        ...testObj,
        questions: chunks[0] || [],
        totalQuestionCount: allQs.length,
        chunkCount: chunks.length,
        updatedAt: Date.now()
      }, { merge: true });
    }

    async function deleteDocFromCloud(colName, docId) {
      if (!db || !fbReady) return;
      try {
        await deleteDoc(doc(db, 'artifacts', appId, 'public', 'data', colName, docId));
        if (colName === 'tests') {
          for (let i = 1; i <= 4; i++) {
            try {
              await deleteDoc(doc(db, 'artifacts', appId, 'public', 'data', 'test_chunks', `${docId}_chunk_${i}`));
            } catch (_) {}
          }
        }
      } catch (_) {}
    }

    async function connectCloudFirebase(customConfigObj = null) {
      try {
        const envConfig = typeof __firebase_config !== 'undefined' ? JSON.parse(__firebase_config) : null;
        const cfg = customConfigObj || EMBEDDED_FIREBASE_CONFIG || (store.firebaseConfigStr ? JSON.parse(store.firebaseConfigStr) : envConfig);
        if (!cfg || !cfg.apiKey) return false;

        const fbApp = initializeApp(cfg, 'master-tnpsc-' + Date.now());
        const fbAuth = getAuth(fbApp);
        db = getFirestore(fbApp);

        if (typeof __initial_auth_token !== 'undefined' && __initial_auth_token) {
          await signInWithCustomToken(fbAuth, __initial_auth_token);
        } else {
          await signInAnonymously(fbAuth);
        }

        return await new Promise((resolve) => {
          onAuthStateChanged(fbAuth, (user) => {
            if (!user) {
              resolve(false);
              return;
            }
            fbReady = true;
            lastLiveSyncTime = Date.now();
            attachCloudListeners();
            render();
            resolve(true);
          });
        });
      } catch (err) {
        console.warn("Cloud connection notice:", err.message);
        return false;
      }
    }

    function attachCloudListeners() {
      if (!db || !fbReady) return;

      onSnapshot(doc(db, 'artifacts', appId, 'public', 'data', 'settings', 'global'), (snap) => {
        if (snap.exists()) {
          const d = snap.data();
          store.settings = { ...store.settings, ...d };
          if (d.sharedGeminiApiKey) store.geminiApiKey = d.sharedGeminiApiKey;
          if (d.sharedGeminiModel) store.geminiModel = d.sharedGeminiModel;
          lastLiveSyncTime = Date.now();
          persistStore();
          render();
        }
      }, () => {});

      onSnapshot(collection(db, 'artifacts', appId, 'public', 'data', 'folders'), async (snap) => {
        if (!snap.empty) {
          store.folders = snap.docs
            .map((d) => ({ id: d.id, ...d.data() }))
            .sort((a, b) => (a.createdAt || 0) - (b.createdAt || 0));
          lastLiveSyncTime = Date.now();
          persistStore();
          render();
        } else if (!snap.metadata.hasPendingWrites) {
          const sSnap = await getDoc(doc(db, 'artifacts', appId, 'public', 'data', 'settings', 'global'));
          if (!sSnap.exists() || !sSnap.data().cloudInitialized) {
            for (const f of DEFAULT_FOLDERS) {
              await setDoc(doc(db, 'artifacts', appId, 'public', 'data', 'folders', f.id), f);
            }
            await setDoc(doc(db, 'artifacts', appId, 'public', 'data', 'settings', 'global'), { cloudInitialized: true }, { merge: true });
          }
        }
      }, () => {});

      onSnapshot(collection(db, 'artifacts', appId, 'public', 'data', 'tests'), async (snap) => {
        if (!snap.empty) {
          rawCloudTests = snap.docs.map((d) => ({ id: d.id, ...d.data() }));
          lastLiveSyncTime = Date.now();
          rebuildMergedCloudTests();
        } else if (!snap.metadata.hasPendingWrites) {
          const sSnap = await getDoc(doc(db, 'artifacts', appId, 'public', 'data', 'settings', 'global'));
          if (!sSnap.exists() || !sSnap.data().testsInitialized) {
            for (const t of DEFAULT_TESTS) {
              await syncTestToCloudLive(t);
            }
            await setDoc(doc(db, 'artifacts', appId, 'public', 'data', 'settings', 'global'), { testsInitialized: true }, { merge: true });
          }
        }
      }, () => {});

      onSnapshot(collection(db, 'artifacts', appId, 'public', 'data', 'test_chunks'), (snap) => {
        const map = {};
        snap.docs.forEach((d) => {
          map[d.id] = d.data().questions || [];
        });
        cloudChunksMap = map;
        rebuildMergedCloudTests();
      }, () => {});

      onSnapshot(collection(db, 'artifacts', appId, 'public', 'data', 'users'), (snap) => {
        if (!snap.empty) {
          store.users = snap.docs.map((d) => ({ id: d.id, ...d.data() }));
          refreshCurrentUserFromStore();
          persistStore();
          render();
        }
      }, () => {});

      onSnapshot(collection(db, 'artifacts', appId, 'public', 'data', 'attempts'), (snap) => {
        if (!snap.empty) {
          store.attempts = snap.docs
            .map((d) => ({ id: d.id, ...d.data() }))
            .sort((a, b) => (b.submittedAt || 0) - (a.submittedAt || 0));
          persistStore();
          render();
        }
      }, () => {});
    }

    connectCloudFirebase();

    // =========================================================================
    // 5. OPTION SHUFFLER & TWO-COLUMN MATCH-THE-FOLLOWING FORMATTER
    // =========================================================================
    function shuffleQuestionOptions(q, forcedSlot = null) {
      const optsTa = Array.isArray(q.optionsTa) && q.optionsTa.length === 4 ? [...q.optionsTa] : ["A", "B", "C", "D"];
      const optsEn = Array.isArray(q.optionsEn) && q.optionsEn.length === 4 ? [...q.optionsEn] : [...optsTa];
      const origCorrect = typeof q.correctIndex === 'number' && q.correctIndex >= 0 && q.correctIndex <= 3 ? q.correctIndex : 0;

      const paired = [0, 1, 2, 3].map((idx) => ({
        ta: optsTa[idx],
        en: optsEn[idx],
        isCorrect: idx === origCorrect
      }));

      for (let i = paired.length - 1; i > 0; i--) {
        const j = Math.floor(Math.random() * (i + 1));
        [paired[i], paired[j]] = [paired[j], paired[i]];
      }

      if (forcedSlot !== null && forcedSlot >= 0 && forcedSlot <= 3) {
        const curPos = paired.findIndex((p) => p.isCorrect);
        if (curPos !== -1 && curPos !== forcedSlot) {
          [paired[curPos], paired[forcedSlot]] = [paired[forcedSlot], paired[curPos]];
        }
      }

      return {
        ...q,
        optionsTa: paired.map((p) => p.ta),
        optionsEn: paired.map((p) => p.en),
        correctIndex: Math.max(0, paired.findIndex((p) => p.isCorrect))
      };
    }

    function renderFormattedQuestionHtml(text, isTamil = false, compact = false) {
      if (!text) return '';
      const lines = text.split('\n').map((l) => l.trim()).filter(Boolean);
      const isMatchHeader = lines.length >= 3 && /பொருத்துக|match\s+the\s+following|list\s*[-–]?\s*i/i.test(lines[0]);
      const pairRegex = /^([1-4]|[ivx]+|[A-D])[.)\]]\s*(.+?)\s*(?:[-–—]+|:|\s{2,})\s*(\(?[a-d1-4]\)?[.)\]]?\s*.+)$/i;

      const rows = [];
      const startIdx = isMatchHeader ? 1 : 0;
      for (let i = startIdx; i < lines.length; i++) {
        const m = lines[i].match(pairRegex);
        if (m) {
          rows.push({ leftNum: m[1], leftText: m[2].trim(), rightText: m[3].trim() });
        }
      }

      if (rows.length >= 3) {
        const header = isMatchHeader ? lines[0] : (isTamil ? 'பொருத்துக:' : 'Match the following:');
        return `
          <div class="mb-3">
            <p class="font-extrabold mb-2 ${isTamil ? 'text-indigo-950 text-sm sm:text-base' : 'text-slate-800 text-xs sm:text-sm'}">${escapeHtml(header)}</p>
            <div class="overflow-hidden rounded-xl border border-indigo-200 bg-white shadow-xs">
              <div class="grid grid-cols-2 bg-gradient-to-r from-indigo-950 to-purple-900 text-amber-200 text-[11px] font-extrabold uppercase tracking-wider px-3 py-2">
                <div>${isTamil ? 'பட்டியல் I (இடது)' : 'List I (Left Column)'}</div>
                <div class="border-l border-white/20 pl-3">${isTamil ? 'பட்டியல் II (வலது)' : 'List II (Right Column)'}</div>
              </div>
              <div class="divide-y divide-slate-200">
                ${rows.map((r) => `
                  <div class="grid grid-cols-2 text-xs sm:text-sm">
                    <div class="p-2.5 font-semibold text-slate-900 flex items-start gap-2">
                      <span class="px-1.5 py-0.5 rounded bg-indigo-100 text-indigo-900 font-extrabold text-[11px] shrink-0">${escapeHtml(r.leftNum)}.</span>
                      <span>${escapeHtml(r.leftText)}</span>
                    </div>
                    <div class="p-2.5 font-semibold text-slate-800 border-l border-slate-200 bg-slate-50/60">${escapeHtml(r.rightText)}</div>
                  </div>
                `).join('')}
              </div>
            </div>
          </div>
        `;
      }

      const cls = compact
        ? (isTamil ? 'text-sm font-bold text-slate-900 mb-1.5 whitespace-pre-line' : 'text-xs sm:text-sm text-slate-700 mb-3 whitespace-pre-line')
        : (isTamil ? 'text-base sm:text-lg font-bold text-slate-900 mb-3 whitespace-pre-line' : 'text-sm sm:text-base text-slate-700 mb-5 whitespace-pre-line');
      return `<p class="${cls}">${escapeHtml(text)}</p>`;
    }

    // =========================================================================
    // 6. GEMINI API VERIFIER & BATCH GENERATOR (UP TO 200 QUESTIONS)
    // =========================================================================
    async function verifyGeminiApiKeyAndModel(apiKeyToTest) {
      const cleanKey = (apiKeyToTest || '').trim();
      if (!cleanKey) {
        return { ok: false, error: 'Please enter a Gemini API Key.' };
      }

      try {
        const listRes = await fetch(`https://generativelanguage.googleapis.com/v1beta/models?key=${cleanKey}`);
        const listData = await listRes.json();
        if (!listRes.ok) {
          const errMsg = listData?.error?.message || `HTTP ${listRes.status}`;
          return { ok: false, error: `Invalid API Key: ${errMsg}` };
        }

        const availableModels = (listData.models || [])
          .map((m) => (m.name || '').replace('models/', ''))
          .filter((name) => name.includes('gemini'));

        const preferredOrder = [
          'gemini-3.5-flash',
          'gemini-3-flash-preview',
          'gemini-2.5-flash',
          'gemini-2.0-flash',
          'gemini-1.5-flash'
        ];
        const chosenModel =
          preferredOrder.find((m) => availableModels.includes(m)) ||
          availableModels.find((m) => m.includes('flash')) ||
          availableModels[0] ||
          'gemini-2.5-flash';

        const pingRes = await fetch(
          `https://generativelanguage.googleapis.com/v1beta/models/${chosenModel}:generateContent?key=${cleanKey}`,
          {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({
              contents: [{ parts: [{ text: 'Reply with OK' }] }],
              generationConfig: { maxOutputTokens: 5 }
            })
          }
        );

        if (!pingRes.ok) {
          const pingErr = await pingRes.json().catch(() => ({}));
          return {
            ok: false,
            error: `Key recognized, but generation failed on ${chosenModel}: ${pingErr?.error?.message || pingRes.status}`
          };
        }

        return {
          ok: true,
          model: chosenModel,
          availableModels: availableModels.slice(0, 6)
        };
      } catch (err) {
        return { ok: false, error: `Network error verifying key: ${err.message}` };
      }
    }

    async function generateBatchFromGemini(sourceText, langMode, count, examLevel, existingStems) {
      const apiKey = (store.geminiApiKey || '').trim();
      if (!apiKey) {
        throw new Error("MISSING_API_KEY");
      }
      const activeModel = (store.geminiModel || 'gemini-2.5-flash').trim();
      const apiUrl = `https://generativelanguage.googleapis.com/v1beta/models/${activeModel}:generateContent?key=${apiKey}`;

      const avoid = existingStems.length > 0
        ? `\nAvoid repeating these concepts:\n- ${existingStems.slice(-25).join('\n- ')}`
        : '';

      const systemPrompt = `You are a Senior TNPSC Question Setter (${examLevel}).
Generate exactly ${count} exam-authentic Multiple Choice Questions in JSON array format.
Include a mix of Statement & Reason (கூற்று மற்றும் காரணம்), Match the Following (பொருத்துக formatted as:\nபொருத்துக:\n1. Left - (a) Right\n2. Left - (b) Right\n3. Left - (c) Right\n4. Left - (d) Right), and direct MCQs.
CRITICAL: Randomize correctIndex evenly across 0, 1, 2, 3 so options are mingled and NOT always 0 (A).
Language preference: ${langMode} (always populate both questionTa/optionsTa/explanationTa and questionEn/optionsEn/explanationEn).`;

      const payload = {
        contents: [{ parts: [{ text: `Source Content:\n${sourceText}\n\nGenerate ${count} unique TNPSC MCQs.${avoid}` }] }],
        systemInstruction: { parts: [{ text: systemPrompt }] },
        generationConfig: {
          responseMimeType: "application/json",
          responseSchema: {
            type: "ARRAY",
            items: {
              type: "OBJECT",
              properties: {
                questionTa: { type: "STRING" },
                questionEn: { type: "STRING" },
                optionsTa: { type: "ARRAY", items: { type: "STRING" } },
                optionsEn: { type: "ARRAY", items: { type: "STRING" } },
                correctIndex: { type: "INTEGER" },
                explanationTa: { type: "STRING" },
                explanationEn: { type: "STRING" }
              },
              required: ["questionTa", "questionEn", "optionsTa", "optionsEn", "correctIndex", "explanationTa", "explanationEn"]
            }
          }
        }
      };

      const res = await fetch(apiUrl, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(payload)
      });
      if (!res.ok) throw new Error(`Gemini API HTTP ${res.status}`);
      const data = await res.json();
      const raw = data?.candidates?.[0]?.content?.parts?.[0]?.text;
      const parsed = JSON.parse(raw);

      const deck = Array.from({ length: parsed.length }, (_, i) => i % 4);
      for (let i = deck.length - 1; i > 0; i--) {
        const j = Math.floor(Math.random() * (i + 1));
        [deck[i], deck[j]] = [deck[j], deck[i]];
      }

      return parsed.map((q, idx) =>
        shuffleQuestionOptions(
          {
            id: `ai_${Date.now()}_${Math.random().toString(36).slice(2, 6)}_${idx}`,
            questionTa: q.questionTa || q.questionEn,
            questionEn: q.questionEn || q.questionTa,
            optionsTa: q.optionsTa?.length === 4 ? q.optionsTa : q.optionsEn,
            optionsEn: q.optionsEn?.length === 4 ? q.optionsEn : q.optionsTa,
            correctIndex: typeof q.correctIndex === 'number' ? q.correctIndex : 0,
            explanationTa: q.explanationTa || '',
            explanationEn: q.explanationEn || ''
          },
          deck[idx]
        )
      );
    }

    // =========================================================================
    // 7. RENDER VIEWS
    // =========================================================================
    function renderLoginView() {
      const m = ui.authMode;
      return `
        <div class="min-h-screen relative overflow-hidden bg-gradient-to-br from-indigo-950 via-purple-950 to-rose-950 flex flex-col justify-between p-4 sm:p-8">
          <div class="pointer-events-none absolute -top-32 -left-32 w-96 h-96 rounded-full bg-amber-500/20 blur-3xl"></div>
          <div class="pointer-events-none absolute top-1/3 -right-32 w-96 h-96 rounded-full bg-fuchsia-600/20 blur-3xl"></div>

          <header class="relative z-10 max-w-4xl w-full mx-auto text-center pt-2 pb-4">
            <div class="inline-flex items-center justify-center w-16 h-16 rounded-2xl bg-gradient-to-tr from-amber-500 via-yellow-400 to-amber-300 text-indigo-950 font-black text-2xl shadow-2xl shadow-amber-500/40 ring-4 ring-amber-400/30 mb-3">
              👑
            </div>
            <h1 class="text-3xl sm:text-5xl font-black tracking-tight bg-gradient-to-r from-amber-200 via-yellow-300 to-amber-500 bg-clip-text text-transparent">
              MASTER TNPSC
            </h1>
            <p class="text-amber-100/90 text-xs sm:text-sm font-semibold tracking-widest uppercase mt-1.5">
              தமிழ்நாடு அரசுப் பணியாளர் தேர்வாணையம் • Royal AI Exam & Test Portal
            </p>
          </header>

          <main class="relative z-10 max-w-xl w-full mx-auto my-auto">
            <div class="mb-5 p-4 rounded-2xl bg-gradient-to-r from-amber-500/20 via-purple-900/40 to-rose-500/20 backdrop-blur-md border border-amber-400/40 text-center shadow-xl">
              <p class="text-amber-200 font-bold text-xs sm:text-sm leading-relaxed">
                “எண்ணிய எண்ணியாங்கு எய்துப எண்ணியார் திண்ணியர் ஆகப் பெறின்.”
              </p>
              <p class="text-amber-100/80 text-[11px] sm:text-xs italic mt-1">
                “Dream big, stay resolute, and victory in TNPSC is yours — Your hard work today builds your legacy tomorrow.”
              </p>
            </div>

            <div class="bg-white/95 backdrop-blur-xl rounded-3xl shadow-2xl overflow-hidden border-2 border-amber-400/60">
              <div class="h-2 w-full bg-gradient-to-r from-amber-400 via-rose-500 to-indigo-600"></div>
              <div class="p-6 sm:p-9">
                <div class="grid grid-cols-3 gap-1.5 p-1.5 bg-gradient-to-r from-indigo-50 via-purple-50 to-amber-50 rounded-2xl border border-purple-200/70 mb-6">
                  <button type="button" data-authmode="login" class="auth-tab-btn py-2.5 px-2 rounded-xl text-xs sm:text-sm font-extrabold transition ${m === 'login' ? 'bg-gradient-to-r from-indigo-900 to-purple-900 text-amber-300 shadow-md' : 'text-slate-600'}">
                    Student Login
                  </button>
                  <button type="button" data-authmode="admin-login" class="auth-tab-btn py-2.5 px-2 rounded-xl text-xs sm:text-sm font-extrabold transition ${m === 'admin-login' ? 'bg-gradient-to-r from-amber-500 to-yellow-500 text-indigo-950 shadow-md' : 'text-slate-600'}">
                    👑 Admin Login
                  </button>
                  <button type="button" data-authmode="register" class="auth-tab-btn py-2.5 px-2 rounded-xl text-xs sm:text-sm font-extrabold transition ${m === 'register' ? 'bg-gradient-to-r from-rose-600 to-purple-800 text-white shadow-md' : 'text-slate-600'}">
                    Register
                  </button>
                </div>

                <div class="text-center mb-5">
                  <h2 class="text-xl sm:text-2xl font-black text-indigo-950">
                    ${m === 'admin-login' ? 'Royal Admin Control Login' : m === 'register' ? 'Create Your Aspirant Account' : 'Welcome Back, Future Officer'}
                  </h2>
                  <p class="text-xs text-slate-500 mt-1">
                    ${m === 'admin-login' ? 'Master Admin Access • Live Test, AI & Folder Controls' : m === 'register' ? 'Register with your Email ID to unlock live & folder-wise tests' : 'Sign in with your registered Email ID and Password'}
                  </p>
                </div>

                ${ui.authError ? `<div class="mb-4 p-3 rounded-xl bg-rose-50 border border-rose-200 text-rose-700 text-xs font-bold">${escapeHtml(ui.authError)}</div>` : ''}

                <form id="auth-form" class="space-y-4">
                  ${m === 'register' ? `
                    <div>
                      <label class="block text-xs font-extrabold uppercase tracking-wider text-indigo-950 mb-1">Full Name (முழுப் பெயர்)</label>
                      <input type="text" id="auth-name" required placeholder="e.g., Karthikeyan S" class="w-full px-4 py-2.5 rounded-xl border-2 border-slate-200 focus:border-purple-700 outline-none text-sm font-medium" />
                    </div>
                  ` : ''}

                  <div>
                    <label class="block text-xs font-extrabold uppercase tracking-wider text-indigo-950 mb-1">Email ID</label>
                    <input type="email" id="auth-email" required placeholder="${m === 'admin-login' ? 'Admin Email ID' : 'aspirant@example.com'}" class="w-full px-4 py-2.5 rounded-xl border-2 border-slate-200 focus:border-purple-700 outline-none text-sm font-medium" />
                  </div>

                  <div>
                    <label class="block text-xs font-extrabold uppercase tracking-wider text-indigo-950 mb-1">Password</label>
                    <input type="password" id="auth-password" required placeholder="••••••••" class="w-full px-4 py-2.5 rounded-xl border-2 border-slate-200 focus:border-purple-700 outline-none text-sm font-medium" />
                  </div>

                  ${m === 'register' ? `
                    <div class="grid grid-cols-1 sm:grid-cols-2 gap-3">
                      <div>
                        <label class="block text-xs font-extrabold uppercase tracking-wider text-indigo-950 mb-1">Target TNPSC Exam</label>
                        <select id="auth-target" class="w-full px-3.5 py-2.5 rounded-xl border-2 border-slate-200 text-sm bg-white font-medium">
                          <option value="Group 4 / VAO">TNPSC Group 4 & VAO</option>
                          <option value="Group 2 / 2A">TNPSC Group 2 / 2A</option>
                          <option value="Group 1">TNPSC Group 1</option>
                        </select>
                      </div>
                      <div>
                        <label class="block text-xs font-extrabold uppercase tracking-wider text-indigo-950 mb-1">Medium</label>
                        <select id="auth-lang" class="w-full px-3.5 py-2.5 rounded-xl border-2 border-slate-200 text-sm bg-white font-medium">
                          <option value="bilingual">Bilingual (தமிழ் & English)</option>
                          <option value="tamil">Tamil Only (தமிழ்)</option>
                          <option value="english">English Only</option>
                        </select>
                      </div>
                    </div>
                  ` : ''}

                  <button type="submit" class="w-full py-3.5 rounded-xl font-black text-sm tracking-wide shadow-xl transition ${
                    m === 'admin-login'
                      ? 'bg-gradient-to-r from-amber-500 via-yellow-500 to-amber-400 text-indigo-950'
                      : 'bg-gradient-to-r from-indigo-900 via-purple-900 to-rose-800 text-amber-200'
                  }">
                    ${m === 'admin-login' ? 'Login to Master Admin Control →' : m === 'login' ? 'Login to MASTER TNPSC →' : 'Complete Registration →'}
                  </button>
                </form>
              </div>
            </div>
          </main>

          <footer class="relative z-10 text-center text-amber-200/80 text-xs py-3 max-w-2xl mx-auto">
            <p class="font-semibold">“முயற்சி திருவினையாக்கும்” — Perseverance creates prosperity • MASTER TNPSC</p>
          </footer>
        </div>
      `;
    }

    function renderCBTExamView() {
      const test = ui.activeExam;
      const questions = test.questions || [];
      const q = questions[ui.examCurrentIdx] || questions[0];
      const mins = Math.floor(ui.examSecondsLeft / 60);
      const secs = ui.examSecondsLeft % 60;
      const lang = ui.examLang;

      return `
        <div class="min-h-screen bg-slate-100 flex flex-col">
          <header class="bg-gradient-to-r from-indigo-950 via-purple-950 to-slate-950 text-white px-4 sm:px-6 py-3 flex flex-wrap items-center justify-between gap-3 shadow">
            <div>
              <h1 class="font-extrabold text-sm sm:text-base">${escapeHtml(test.title)}</h1>
              <p class="text-[11px] text-amber-200">Candidate: ${escapeHtml(ui.currentUser.fullName)} • Q.${ui.examCurrentIdx + 1} of ${questions.length}</p>
            </div>
            <div class="flex items-center gap-2 sm:gap-3">
              <div class="flex bg-indigo-900 rounded-lg p-0.5 text-xs font-bold">
                ${['tamil', 'english', 'bilingual'].map((l) => `
                  <button data-examlang="${l}" class="exam-lang-btn px-2.5 py-1 rounded-md ${lang === l ? 'bg-amber-400 text-indigo-950' : 'text-indigo-200'}">
                    ${l === 'tamil' ? 'தமிழ்' : l === 'english' ? 'ENG' : 'BOTH'}
                  </button>
                `).join('')}
              </div>
              <div id="exam-timer-box" class="px-3 py-1.5 rounded-lg bg-slate-900 border border-amber-400/40 text-amber-300 font-mono font-bold text-sm">
                ⏱ ${String(mins).padStart(2, '0')}:${String(secs).padStart(2, '0')}
              </div>
              <button id="btn-submit-exam" class="px-4 py-2 rounded-lg bg-emerald-600 hover:bg-emerald-500 text-white text-xs sm:text-sm font-extrabold shadow">
                Submit Test
              </button>
            </div>
          </header>

          <div class="flex-1 max-w-7xl w-full mx-auto p-4 sm:p-6 grid grid-cols-1 lg:grid-cols-12 gap-6">
            <div class="lg:col-span-8 bg-white rounded-2xl border border-slate-200 p-5 sm:p-7 shadow-sm flex flex-col justify-between">
              <div>
                <div class="flex items-center justify-between pb-3 mb-4 border-b border-slate-100">
                  <span class="px-3 py-1 rounded-lg bg-indigo-950 text-amber-300 text-xs font-extrabold">Question ${ui.examCurrentIdx + 1} / ${questions.length}</span>
                  <button id="btn-mark-review" class="px-3 py-1 rounded-lg text-xs font-bold border ${ui.examMarked[ui.examCurrentIdx] ? 'bg-purple-100 border-purple-400 text-purple-900' : 'bg-slate-50 border-slate-200 text-slate-600'}">
                    🚩 ${ui.examMarked[ui.examCurrentIdx] ? 'Marked for Review' : 'Mark for Review'}
                  </button>
                </div>

                ${(lang === 'tamil' || lang === 'bilingual') ? renderFormattedQuestionHtml(q.questionTa, true, false) : ''}
                ${(lang === 'english' || lang === 'bilingual') ? renderFormattedQuestionHtml(q.questionEn, false, false) : ''}

                <div class="space-y-3 mt-4">
                  ${[0, 1, 2, 3].map((optIdx) => {
                    const selected = ui.examAnswers[ui.examCurrentIdx] === optIdx;
                    return `
                      <button data-optidx="${optIdx}" class="exam-opt-btn w-full text-left p-3.5 sm:p-4 rounded-xl border-2 transition flex items-start gap-3 ${selected ? 'border-indigo-900 bg-indigo-50 text-indigo-950 font-bold' : 'border-slate-200 hover:border-indigo-300 text-slate-800'}">
                        <span class="w-7 h-7 rounded-full flex items-center justify-center text-xs font-extrabold shrink-0 ${selected ? 'bg-indigo-900 text-amber-300' : 'bg-slate-100 text-slate-700'}">
                          ${['A', 'B', 'C', 'D'][optIdx]}
                        </span>
                        <div class="text-sm space-y-0.5">
                          ${(lang === 'tamil' || lang === 'bilingual') ? `<div>${escapeHtml(q.optionsTa?.[optIdx] || '')}</div>` : ''}
                          ${(lang === 'english' || lang === 'bilingual') ? `<div class="${lang === 'bilingual' ? 'text-xs text-slate-600' : ''}">${escapeHtml(q.optionsEn?.[optIdx] || '')}</div>` : ''}
                        </div>
                      </button>
                    `;
                  }).join('')}
                </div>
              </div>

              <div class="pt-6 mt-6 border-t border-slate-100 flex flex-wrap items-center justify-between gap-2">
                <div class="flex gap-2">
                  <button id="btn-prev-q" ${ui.examCurrentIdx === 0 ? 'disabled' : ''} class="px-4 py-2 rounded-xl border border-slate-300 disabled:opacity-40 text-xs font-bold">
                    ← Previous
                  </button>
                  <button id="btn-clear-q" class="px-3 py-2 rounded-xl text-xs font-bold text-slate-500 hover:bg-slate-100">
                    Clear
                  </button>
                </div>
                <button id="btn-next-q" class="px-5 py-2.5 rounded-xl bg-indigo-900 hover:bg-indigo-800 text-white text-xs font-extrabold">
                  ${ui.examCurrentIdx < questions.length - 1 ? 'Save & Next →' : 'Finish & Submit'}
                </button>
              </div>
            </div>

            <div class="lg:col-span-4 bg-white rounded-2xl border border-slate-200 p-5 shadow-sm flex flex-col justify-between">
              <div>
                <h3 class="font-extrabold text-sm text-slate-900 mb-3">Question Palette (${Object.keys(ui.examAnswers).length}/${questions.length} Answered)</h3>
                <div class="grid grid-cols-5 gap-2 max-h-[380px] overflow-y-auto pr-1 custom-scrollbar">
                  ${questions.map((_, idx) => {
                    const ans = ui.examAnswers[idx] !== undefined;
                    const mrk = ui.examMarked[idx];
                    const cur = idx === ui.examCurrentIdx;
                    let cls = 'bg-slate-100 text-slate-700 border-slate-200';
                    if (mrk) cls = 'bg-purple-600 text-white border-purple-700';
                    else if (ans) cls = 'bg-emerald-600 text-white border-emerald-700';
                    return `<button data-qjump="${idx}" class="q-jump-btn h-9 rounded-lg border text-xs font-extrabold ${cls} ${cur ? 'ring-2 ring-amber-500' : ''}">${idx + 1}</button>`;
                  }).join('')}
                </div>
              </div>
              <button id="btn-exit-exam" class="w-full mt-4 py-2 rounded-xl border border-slate-300 text-xs font-bold text-slate-600 hover:bg-slate-50">
                Exit Exam Without Submitting
              </button>
            </div>
          </div>
        </div>
      `;
    }

    function renderReviewView() {
      const att = ui.reviewAttempt;
      const test = store.tests.find((t) => t.id === att.testId) || att.testSnapshot;
      const questions = test?.questions || [];
      return `
        <div class="min-h-screen bg-slate-50 p-4 sm:p-8">
          <div class="max-w-5xl mx-auto space-y-6">
            <div class="bg-gradient-to-r from-indigo-950 via-purple-950 to-slate-950 text-white rounded-2xl p-6 sm:p-8 shadow-lg flex flex-col sm:flex-row items-start sm:items-center justify-between gap-4">
              <div>
                <span class="px-3 py-1 rounded-full bg-amber-400/20 text-amber-300 text-xs font-bold">MASTER TNPSC Scorecard</span>
                <h1 class="text-xl sm:text-2xl font-extrabold mt-2">${escapeHtml(att.testTitle)}</h1>
                <p class="text-purple-200 text-xs mt-1">Aspirant: ${escapeHtml(att.userName)} • Time: ${Math.floor(att.timeTakenSeconds / 60)}m ${att.timeTakenSeconds % 60}s</p>
              </div>
              <div class="text-center px-5 py-3 rounded-2xl bg-white/10 border border-amber-400/30">
                <div class="text-2xl sm:text-3xl font-black text-amber-400">${att.score} / ${att.totalQuestions}</div>
                <div class="text-xs font-bold text-purple-100">Accuracy: ${att.accuracy}%</div>
              </div>
            </div>

            <button id="btn-back-dashboard" class="px-5 py-2.5 rounded-xl bg-indigo-950 text-amber-300 text-sm font-bold shadow">
              ← Back to Dashboard
            </button>

            <div class="space-y-4">
              ${questions.map((q, idx) => {
                const userAns = att.answers?.[idx];
                const ok = userAns === q.correctIndex;
                return `
                  <div class="bg-white rounded-2xl border border-slate-200 p-5 shadow-sm space-y-3">
                    <div class="flex items-center justify-between">
                      <span class="px-2.5 py-0.5 rounded bg-slate-900 text-white text-xs font-bold">Q.${idx + 1}</span>
                      <span class="px-2.5 py-0.5 rounded text-xs font-bold ${userAns === undefined ? 'bg-slate-100 text-slate-600' : ok ? 'bg-emerald-100 text-emerald-800' : 'bg-red-100 text-red-800'}">
                        ${userAns === undefined ? 'Unanswered' : ok ? 'Correct ✓' : 'Incorrect ✗'}
                      </span>
                    </div>
                    ${renderFormattedQuestionHtml(q.questionTa, true, true)}
                    ${renderFormattedQuestionHtml(q.questionEn, false, true)}
                    <div class="grid grid-cols-1 sm:grid-cols-2 gap-2 text-xs">
                      ${[0, 1, 2, 3].map((optIdx) => {
                        const isRight = q.correctIndex === optIdx;
                        const isUser = userAns === optIdx;
                        let cls = 'border-slate-200 bg-slate-50';
                        if (isRight) cls = 'border-emerald-500 bg-emerald-50 text-emerald-950 font-bold';
                        else if (isUser) cls = 'border-red-400 bg-red-50 text-red-900 font-bold';
                        return `<div class="p-2.5 rounded-lg border ${cls}">(${['A', 'B', 'C', 'D'][optIdx]}) ${escapeHtml(q.optionsTa?.[optIdx] || '')} / ${escapeHtml(q.optionsEn?.[optIdx] || '')}</div>`;
                      }).join('')}
                    </div>
                    <div class="p-3 rounded-xl bg-indigo-50/70 border border-indigo-100 text-xs text-indigo-950">
                      <strong>Explanation / விளக்கம்:</strong> ${escapeHtml(q.explanationTa || '')} — ${escapeHtml(q.explanationEn || '')}
                    </div>
                  </div>
                `;
              }).join('')}
            </div>
          </div>
        </div>
      `;
    }

    function renderMainPortal() {
      const user = ui.currentUser;
      const isAdmin = user.role === 'admin';
      const liveTests = store.tests.filter((t) => t.status === 'live');
      const myAttempts = store.attempts.filter((a) => a.userEmail === user.email);

      return `
        <div class="min-h-screen bg-slate-50 flex flex-col">
          ${store.settings.announcement ? `
            <div class="bg-gradient-to-r from-amber-500 via-yellow-400 to-amber-500 text-indigo-950 px-4 py-1.5 text-xs font-extrabold text-center">
              📢 ${escapeHtml(store.settings.announcement)}
            </div>
          ` : ''}

          <header class="bg-gradient-to-r from-indigo-950 via-purple-950 to-slate-950 text-white shadow-md sticky top-0 z-30 border-b border-amber-500/30">
            <div class="max-w-7xl mx-auto px-4 sm:px-6 py-3 flex flex-wrap items-center justify-between gap-3">
              <div class="flex items-center gap-3">
                <div class="w-10 h-10 rounded-xl bg-gradient-to-tr from-amber-500 to-yellow-300 text-indigo-950 font-black flex items-center justify-center text-lg shadow">👑</div>
                <div>
                  <div class="flex items-center gap-2">
                    <span class="font-black text-base sm:text-lg bg-gradient-to-r from-amber-200 to-amber-400 bg-clip-text text-transparent">MASTER TNPSC</span>
                    <span class="px-2 py-0.5 rounded text-[10px] font-extrabold uppercase ${isAdmin ? 'bg-amber-400 text-indigo-950' : 'bg-emerald-400 text-indigo-950'}">
                      ${isAdmin ? 'Master Admin' : 'Student Portal'}
                    </span>
                  </div>
                  <p class="text-[11px] text-purple-200 hidden sm:block">${escapeHtml(user.fullName)} (${escapeHtml(user.email)})</p>
                </div>
              </div>

              <div class="flex items-center gap-2">
                <span class="hidden sm:inline-flex items-center gap-1.5 px-2.5 py-1 rounded-full text-[11px] font-bold border ${fbReady ? 'bg-emerald-950/90 border-emerald-500/40 text-emerald-300' : 'bg-amber-950/80 border-amber-500/40 text-amber-200'}">
                  <span class="w-2 h-2 rounded-full ${fbReady ? 'bg-emerald-400 animate-pulse' : 'bg-amber-400'}"></span>
                  ${fbReady ? 'Cloud Synced • Live' : 'Local Mode (Link Cloud in Controls)'}
                </span>
                <button id="btn-logout" class="px-3 py-1.5 rounded-lg bg-rose-600/25 hover:bg-rose-600 text-rose-100 text-xs font-bold">
                  Logout
                </button>
              </div>
            </div>

            <div class="bg-indigo-950/90 border-t border-white/10 overflow-x-auto">
              <div class="max-w-7xl mx-auto px-4 sm:px-6 flex items-center gap-1.5 py-1.5">
                ${[
                  { id: 'dashboard', label: 'Dashboard' },
                  ...(isAdmin ? [{ id: 'ai-builder', label: '✨ AI Test Generator (Max 200 Qs)' }] : []),
                  { id: 'live-tests', label: `🔴 Live Tests (${liveTests.length})` },
                  { id: 'folders', label: `📁 Folder Tests (${store.folders.length})` },
                  ...(!isAdmin ? [{ id: 'student-ai', label: '✨ AI Self-Practice' }] : []),
                  ...(isAdmin ? [{ id: 'users', label: `👥 Students (${store.users.length})` }, { id: 'settings', label: '⚙️ Site & API Controls' }] : [])
                ].map((t) => `
                  <button data-navtab="${t.id}" class="nav-tab-btn px-3.5 py-2 rounded-lg text-xs sm:text-sm font-bold whitespace-nowrap transition ${ui.activeTab === t.id ? 'bg-amber-400 text-indigo-950 shadow' : 'text-purple-100 hover:bg-white/10'}">
                    ${t.label}
                  </button>
                `).join('')}
              </div>
            </div>
          </header>

          <main class="flex-1 max-w-7xl w-full mx-auto px-4 sm:px-6 py-6">
            ${ui.activeTab === 'dashboard' ? renderDashboardContent(isAdmin, liveTests, myAttempts) : ''}
            ${(ui.activeTab === 'ai-builder' || ui.activeTab === 'student-ai') ? renderAIBuilderContent(isAdmin) : ''}
            ${ui.activeTab === 'live-tests' ? renderLiveTestsContent(isAdmin, liveTests) : ''}
            ${ui.activeTab === 'folders' ? renderFoldersContent(isAdmin) : ''}
            ${ui.activeTab === 'users' && isAdmin ? renderUsersContent() : ''}
            ${ui.activeTab === 'settings' && isAdmin ? renderSettingsContent() : ''}
          </main>

          ${ui.editingTestId ? renderEditQuestionsModal() : ''}
        </div>
      `;
    }

    function renderDashboardContent(isAdmin, liveTests, myAttempts) {
      return `
        <div class="space-y-6">
          <div class="bg-gradient-to-r from-indigo-950 via-purple-900 to-rose-900 rounded-2xl p-6 sm:p-8 text-white shadow-lg flex flex-col md:flex-row items-start md:items-center justify-between gap-6 border border-amber-400/30">
            <div>
              <span class="px-3 py-1 rounded-full bg-amber-400/20 text-amber-300 text-xs font-bold">
                ${isAdmin ? 'Master Admin Control Center' : 'TNPSC Aspirant Dashboard'}
              </span>
              <h1 class="text-2xl sm:text-3xl font-black mt-2">Vanakkam, ${escapeHtml(ui.currentUser.fullName)}!</h1>
              <p class="text-purple-100 text-xs sm:text-sm mt-1 max-w-2xl">
                ${isAdmin
                  ? 'Generate up to 200 bilingual MCQs from SCERT lessons, topics, or PDFs. Launch Live Tests, edit questions live across all student devices, and archive tests into Folders.'
                  : 'Join ongoing Live Tests or practice SCERT Samacheer Kalvi folder-wise tests anytime in Tamil, English, or Bilingual mode.'}
              </p>
            </div>
            <button data-navtab="${isAdmin ? 'ai-builder' : 'live-tests'}" class="nav-tab-btn px-5 py-3 rounded-xl bg-gradient-to-r from-amber-400 to-yellow-300 text-indigo-950 font-black text-sm shadow-lg shrink-0">
              ${isAdmin ? '✨ Create AI Test (Max 200 Qs)' : `▶ Enter Live Tests (${liveTests.length})`}
            </button>
          </div>

          <div class="grid grid-cols-2 lg:grid-cols-4 gap-4">
            <div class="p-5 rounded-2xl bg-white border border-slate-200 shadow-sm">
              <p class="text-xs font-bold uppercase text-slate-500">Live Tests</p>
              <p class="text-3xl font-black text-rose-600 mt-1">${liveTests.length}</p>
            </div>
            <div class="p-5 rounded-2xl bg-white border border-slate-200 shadow-sm">
              <p class="text-xs font-bold uppercase text-slate-500">Total Question Banks</p>
              <p class="text-3xl font-black text-indigo-950 mt-1">${store.tests.length}</p>
            </div>
            <div class="p-5 rounded-2xl bg-white border border-slate-200 shadow-sm">
              <p class="text-xs font-bold uppercase text-slate-500">Folders</p>
              <p class="text-3xl font-black text-amber-600 mt-1">${store.folders.length}</p>
            </div>
            <div class="p-5 rounded-2xl bg-white border border-slate-200 shadow-sm">
              <p class="text-xs font-bold uppercase text-slate-500">${isAdmin ? 'Registered Users' : 'Tests Completed'}</p>
              <p class="text-3xl font-black text-emerald-700 mt-1">${isAdmin ? store.users.length : myAttempts.length}</p>
            </div>
          </div>

          <div class="bg-white rounded-2xl border border-slate-200 p-6 shadow-sm">
            <h2 class="text-lg font-extrabold text-slate-900 mb-4">🔴 Live Examination Hall</h2>
            <div class="grid grid-cols-1 md:grid-cols-2 gap-4">
              ${liveTests.map((t) => `
                <div class="p-4 rounded-xl border-2 border-rose-200 bg-rose-50/30 flex flex-col justify-between gap-3">
                  <div>
                    <div class="flex items-center justify-between text-xs mb-1">
                      <span class="px-2 py-0.5 rounded bg-rose-600 text-white font-bold">LIVE NOW</span>
                      <span class="font-bold text-slate-500">${t.questions?.length || 0} Qs • ${t.durationMinutes} Mins</span>
                    </div>
                    <h3 class="font-extrabold text-slate-900">${escapeHtml(t.title)}</h3>
                    <p class="text-xs text-slate-600 mt-1">${escapeHtml(t.topic)}</p>
                  </div>
                  <div class="flex flex-wrap gap-2 pt-2 border-t border-slate-200/70">
                    <button data-starttest="${t.id}" class="start-test-btn px-4 py-2 rounded-lg bg-indigo-950 text-amber-300 text-xs font-extrabold">
                      ▶ Start Exam
                    </button>
                    ${isAdmin ? `
                      <button data-edittest="${t.id}" class="edit-test-btn px-3 py-2 rounded-lg border border-slate-300 bg-white text-xs font-bold">
                        ✏️ Edit Qs
                      </button>
                      <button data-movetofolder="${t.id}" class="move-folder-btn px-3 py-2 rounded-lg bg-amber-100 text-amber-950 text-xs font-bold">
                        📁 Complete & Move to Folder
                      </button>
                    ` : ''}
                  </div>
                </div>
              `).join('')}
            </div>
          </div>
        </div>
      `;
    }

    function renderAIBuilderContent(isAdmin) {
      const lessons = SCERT_DATA[ui.aiClass]?.[ui.aiSubject] || [];
      return `
        <div class="space-y-6">
          <div class="bg-white rounded-2xl border border-slate-200 p-6 shadow-sm space-y-5">
            <div>
              <h1 class="text-xl sm:text-2xl font-black text-indigo-950">✨ Gemini AI Question Paper Generator (Up to 200 Qs)</h1>
              <p class="text-xs sm:text-sm text-slate-500">Generate TNPSC MCQs with two-column Match-the-Following & shuffled options across (A), (B), (C), (D).</p>
            </div>

            ${!store.geminiApiKey ? `
              <div class="p-4 rounded-xl bg-amber-50 border border-amber-300 text-amber-950 text-xs flex flex-wrap items-center justify-between gap-2">
                <span><strong>Gemini API Key Needed:</strong> Enter & verify your free Gemini API key in <strong>Site & API Controls</strong> to generate live AI questions.</span>
                ${isAdmin ? `<button data-navtab="settings" class="nav-tab-btn px-3 py-1.5 rounded-lg bg-amber-500 text-indigo-950 font-extrabold">Go to API Settings</button>` : ''}
              </div>
            ` : ''}

            <div class="grid grid-cols-3 gap-2">
              ${[
                { id: 'scert', label: '📚 SCERT Samacheer Lesson' },
                { id: 'topic', label: '🔍 Custom Syllabus Topic' },
                { id: 'pdf', label: '📄 Upload PDF / Notes' }
              ].map((tab) => `
                <button data-aisource="${tab.id}" class="ai-source-btn p-3 rounded-xl border-2 text-xs sm:text-sm font-bold ${ui.aiSourceTab === tab.id ? 'border-indigo-900 bg-indigo-50 text-indigo-950' : 'border-slate-200 text-slate-600'}">
                  ${tab.label}
                </button>
              `).join('')}
            </div>

            ${ui.aiSourceTab === 'scert' ? `
              <div class="p-4 rounded-xl bg-slate-50 border border-slate-200 space-y-3">
                <div class="flex justify-between items-center">
                  <span class="text-xs font-extrabold text-indigo-950">SCERT Tamil Nadu Textbook</span>
                  <button id="btn-preset-10th-l5" class="px-3 py-1 rounded-full bg-amber-200 text-amber-950 text-xs font-extrabold">
                    Quick Select: 10th Social - 5th Lesson
                  </button>
                </div>
                <div class="grid grid-cols-1 md:grid-cols-3 gap-3">
                  <select id="ai-class" class="px-3 py-2.5 rounded-xl border border-slate-300 bg-white text-sm font-semibold">
                    ${Object.keys(SCERT_DATA).map((c) => `<option value="${c}" ${ui.aiClass === c ? 'selected' : ''}>${c}</option>`).join('')}
                  </select>
                  <select id="ai-subject" class="px-3 py-2.5 rounded-xl border border-slate-300 bg-white text-sm font-semibold">
                    ${Object.keys(SCERT_DATA[ui.aiClass] || {}).map((s) => `<option value="${s}" ${ui.aiSubject === s ? 'selected' : ''}>${s}</option>`).join('')}
                  </select>
                  <select id="ai-lesson" class="px-3 py-2.5 rounded-xl border border-slate-300 bg-white text-sm font-semibold">
                    ${lessons.map((l) => `<option value="${escapeHtml(l)}" ${ui.aiLesson === l ? 'selected' : ''}>${escapeHtml(l)}</option>`).join('')}
                  </select>
                </div>
              </div>
            ` : ''}

            ${ui.aiSourceTab === 'topic' ? `
              <textarea id="ai-custom-topic" rows="3" placeholder="Enter TNPSC syllabus topic (e.g., Unit 8 Thirukkural, Indian Polity Fundamental Rights...)" class="w-full p-3.5 rounded-xl border border-slate-300 text-sm">${escapeHtml(ui.aiCustomTopic)}</textarea>
            ` : ''}

            ${ui.aiSourceTab === 'pdf' ? `
              <div class="p-5 rounded-xl border-2 border-dashed border-slate-300 text-center">
                <input type="file" id="ai-pdf-input" accept=".pdf,.txt" class="text-xs" />
                ${ui.aiPdfName ? `<p class="text-xs font-bold text-emerald-700 mt-2">Loaded: ${escapeHtml(ui.aiPdfName)} (${ui.aiPdfText.length} chars)</p>` : ''}
              </div>
            ` : ''}

            <div class="grid grid-cols-1 md:grid-cols-3 gap-4">
              <div>
                <label class="block text-xs font-bold uppercase text-slate-600 mb-1">Language Mode</label>
                <select id="ai-lang-mode" class="w-full px-3 py-2.5 rounded-xl border border-slate-300 bg-white text-sm font-bold">
                  <option value="bilingual" ${ui.aiLangMode === 'bilingual' ? 'selected' : ''}>Bilingual (தமிழ் & English)</option>
                  <option value="tamil" ${ui.aiLangMode === 'tamil' ? 'selected' : ''}>Tamil Only (தமிழ்)</option>
                  <option value="english" ${ui.aiLangMode === 'english' ? 'selected' : ''}>English Only</option>
                </select>
              </div>
              <div>
                <label class="block text-xs font-bold uppercase text-slate-600 mb-1">Questions Count (1 to 200)</label>
                <input type="number" id="ai-q-count" min="1" max="200" value="${ui.aiQuestionCount}" class="w-full px-3 py-2.5 rounded-xl border border-slate-300 text-sm font-extrabold" />
              </div>
              <div>
                <label class="block text-xs font-bold uppercase text-slate-600 mb-1">TNPSC Exam Level</label>
                <select id="ai-exam-target" class="w-full px-3 py-2.5 rounded-xl border border-slate-300 bg-white text-sm font-bold">
                  <option value="Group 4 / VAO">Group 4 & VAO</option>
                  <option value="Group 2 / 2A">Group 2 / 2A</option>
                  <option value="Group 1 Prelims">Group 1 Prelims</option>
                </select>
              </div>
            </div>

            <button id="btn-generate-ai" ${ui.aiGenerating ? 'disabled' : ''} class="px-6 py-3 rounded-xl bg-gradient-to-r from-indigo-950 via-purple-900 to-rose-800 text-amber-300 font-black text-sm shadow-lg">
              ${ui.aiGenerating ? `Generating ${ui.aiProgress.current} / ${ui.aiProgress.total} Questions...` : `✨ Generate ${ui.aiQuestionCount} Questions with AI`}
            </button>
          </div>

          ${ui.aiGeneratedQuestions.length > 0 ? `
            <div class="bg-white rounded-2xl border border-slate-200 p-6 shadow-sm space-y-5">
              <div class="flex flex-wrap items-center justify-between gap-3 pb-4 border-b border-slate-200">
                <h2 class="text-lg font-extrabold text-slate-900">Generated Questions (${ui.aiGeneratedQuestions.length})</h2>
                <button id="btn-reshuffle-ai" class="px-3.5 py-2 rounded-xl bg-indigo-100 text-indigo-950 text-xs font-extrabold">
                  🔀 Re-Mingle Options (A/B/C/D)
                </button>
              </div>

              ${isAdmin ? `
                <div class="p-4 rounded-xl bg-indigo-50 border border-indigo-200 grid grid-cols-1 md:grid-cols-12 gap-3 items-end">
                  <div class="md:col-span-5">
                    <label class="block text-xs font-bold mb-1">Test Title</label>
                    <input type="text" id="pub-title" value="${escapeHtml(ui.aiTestTitle)}" class="w-full px-3 py-2 rounded-xl border border-slate-300 bg-white text-xs font-bold" />
                  </div>
                  <div class="md:col-span-3">
                    <label class="block text-xs font-bold mb-1">Folder</label>
                    <select id="pub-folder" class="w-full px-3 py-2 rounded-xl border border-slate-300 bg-white text-xs font-bold">
                      ${store.folders.map((f) => `<option value="${f.id}">${escapeHtml(f.name)}</option>`).join('')}
                    </select>
                  </div>
                  <div class="md:col-span-4 flex gap-2">
                    <button id="btn-pub-live" class="flex-1 py-2.5 rounded-xl bg-rose-600 text-white text-xs font-extrabold">🔴 Launch LIVE</button>
                    <button id="btn-pub-folder" class="flex-1 py-2.5 rounded-xl bg-indigo-950 text-amber-300 text-xs font-extrabold">📁 Add to Folder</button>
                  </div>
                </div>
              ` : `
                <button id="btn-start-instant-practice" class="px-5 py-2.5 rounded-xl bg-emerald-600 text-white text-sm font-extrabold">
                  ▶ Start Practice Now
                </button>
              `}

              <div class="space-y-4 max-h-[550px] overflow-y-auto pr-1 custom-scrollbar">
                ${ui.aiGeneratedQuestions.map((q, idx) => `
                  <div class="p-4 rounded-xl border border-slate-200 bg-slate-50/60">
                    <div class="text-xs font-extrabold text-indigo-950 mb-2">Question ${idx + 1}</div>
                    ${renderFormattedQuestionHtml(q.questionTa, true, true)}
                    ${renderFormattedQuestionHtml(q.questionEn, false, true)}
                    <div class="grid grid-cols-1 sm:grid-cols-2 gap-2 text-xs">
                      ${[0, 1, 2, 3].map((optIdx) => `
                        <div class="p-2.5 rounded-lg border ${q.correctIndex === optIdx ? 'bg-emerald-50 border-emerald-500 text-emerald-950 font-bold' : 'bg-white border-slate-200'}">
                          (${['A', 'B', 'C', 'D'][optIdx]}) ${escapeHtml(q.optionsTa[optIdx])} / ${escapeHtml(q.optionsEn[optIdx])}
                        </div>
                      `).join('')}
                    </div>
                  </div>
                `).join('')}
              </div>
            </div>
          ` : ''}
        </div>
      `;
    }

    function renderLiveTestsContent(isAdmin, liveTests) {
      return `
        <div class="space-y-5">
          <h1 class="text-2xl font-black text-slate-900">🔴 Live Examination Hall</h1>
          <div class="grid grid-cols-1 md:grid-cols-2 gap-5">
            ${liveTests.map((t) => `
              <div class="bg-white rounded-2xl border-2 border-rose-200 p-5 shadow-sm space-y-3">
                <div class="flex justify-between text-xs">
                  <span class="px-2.5 py-0.5 rounded-full bg-rose-600 text-white font-bold">LIVE EXAM</span>
                  <span class="font-bold text-slate-500">${t.questions?.length || 0} Qs • ${t.durationMinutes} Mins</span>
                </div>
                <h3 class="text-lg font-extrabold text-slate-900">${escapeHtml(t.title)}</h3>
                <p class="text-xs text-slate-600">${escapeHtml(t.topic)}</p>
                <div class="flex flex-wrap gap-2 pt-3 border-t border-slate-100">
                  <button data-starttest="${t.id}" class="start-test-btn px-4 py-2 rounded-xl bg-indigo-950 text-amber-300 text-xs font-extrabold">▶ Enter Live Exam</button>
                  ${isAdmin ? `
                    <button data-edittest="${t.id}" class="edit-test-btn px-3 py-2 rounded-xl border border-slate-300 text-xs font-bold">✏️ Edit Qs</button>
                    <button data-movetofolder="${t.id}" class="move-folder-btn px-3 py-2 rounded-xl bg-amber-100 text-amber-950 text-xs font-bold">📁 Complete & Add to Folder</button>
                    <button data-deltest="${t.id}" class="del-test-btn px-3 py-2 rounded-xl text-rose-600 text-xs font-bold">🗑</button>
                  ` : ''}
                </div>
              </div>
            `).join('')}
          </div>
        </div>
      `;
    }

    function renderFoldersContent(isAdmin) {
      const activeFolder = store.folders.find((f) => f.id === ui.selectedFolderId) || store.folders[0];
      const folderTests = activeFolder ? store.tests.filter((t) => t.folderId === activeFolder.id) : [];

      return `
        <div class="space-y-6">
          <div class="flex flex-wrap items-center justify-between gap-3">
            <h1 class="text-2xl font-black text-slate-900">📁 Folder-Wise Anytime Tests</h1>
            ${isAdmin ? `
              <div class="flex gap-2">
                <input type="text" id="new-folder-name" placeholder="New Folder Name..." class="px-3.5 py-2 rounded-xl border border-slate-300 text-xs font-bold" />
                <button id="btn-create-folder" class="px-4 py-2 rounded-xl bg-indigo-950 text-amber-300 text-xs font-extrabold">+ Add Folder</button>
              </div>
            ` : ''}
          </div>

          <div class="grid grid-cols-1 lg:grid-cols-12 gap-6">
            <div class="lg:col-span-4 space-y-2.5">
              ${store.folders.map((f) => {
                const sel = activeFolder?.id === f.id;
                const count = store.tests.filter((t) => t.folderId === f.id).length;
                return `
                  <div data-selfolder="${f.id}" class="sel-folder-btn p-4 rounded-2xl border-2 cursor-pointer transition ${sel ? 'border-indigo-950 bg-indigo-950 text-white shadow' : 'border-slate-200 bg-white text-slate-800'}">
                    <div class="font-extrabold text-sm">${escapeHtml(f.name)}</div>
                    <div class="text-xs ${sel ? 'text-amber-300' : 'text-slate-500'} mt-0.5">${count} Tests Available</div>
                  </div>
                `;
              }).join('')}
            </div>

            <div class="lg:col-span-8 bg-white rounded-2xl border border-slate-200 p-6 shadow-sm space-y-4">
              <h2 class="text-lg font-extrabold text-slate-900 border-b border-slate-100 pb-3">${escapeHtml(activeFolder?.name || 'Folder')}</h2>
              ${folderTests.length === 0 ? `<p class="text-sm text-slate-400 py-8 text-center">No tests in this folder yet.</p>` : folderTests.map((t) => `
                <div class="p-4 rounded-xl border border-slate-200 flex flex-col sm:flex-row sm:items-center justify-between gap-3">
                  <div>
                    <span class="px-2 py-0.5 rounded bg-emerald-100 text-emerald-900 text-[10px] font-bold uppercase">Anytime Practice • ${t.questions?.length || 0} Qs</span>
                    <h3 class="font-extrabold text-slate-900 mt-1">${escapeHtml(t.title)}</h3>
                  </div>
                  <div class="flex flex-wrap gap-2">
                    <button data-starttest="${t.id}" class="start-test-btn px-4 py-2 rounded-xl bg-indigo-950 text-amber-300 text-xs font-extrabold">▶ Take Test</button>
                    ${isAdmin ? `
                      <button data-edittest="${t.id}" class="edit-test-btn px-3 py-2 rounded-xl border border-slate-300 text-xs font-bold">✏️ Edit Qs</button>
                      <button data-golive="${t.id}" class="go-live-btn px-3 py-2 rounded-xl bg-rose-50 text-rose-700 text-xs font-bold">🔴 Go Live</button>
                      <button data-deltest="${t.id}" class="del-test-btn px-3 py-2 rounded-xl text-rose-600 text-xs font-bold">🗑</button>
                    ` : ''}
                  </div>
                </div>
              `).join('')}
            </div>
          </div>
        </div>
      `;
    }

    function renderUsersContent() {
      return `
        <div class="bg-white rounded-2xl border border-slate-200 p-6 shadow-sm overflow-x-auto">
          <h2 class="text-xl font-extrabold text-slate-900 mb-4">Registered Students & Admins (${store.users.length})</h2>
          <table class="w-full text-left text-sm">
            <thead>
              <tr class="border-b border-slate-200 text-xs uppercase text-slate-500">
                <th class="py-2.5 px-3">Name</th>
                <th class="py-2.5 px-3">Email ID</th>
                <th class="py-2.5 px-3">Target</th>
                <th class="py-2.5 px-3">Role</th>
              </tr>
            </thead>
            <tbody class="divide-y divide-slate-100">
              ${store.users.map((u) => `
                <tr>
                  <td class="py-2.5 px-3 font-bold">${escapeHtml(u.fullName)}</td>
                  <td class="py-2.5 px-3 text-xs text-slate-600">${escapeHtml(u.email)}</td>
                  <td class="py-2.5 px-3 text-xs">${escapeHtml(u.targetExam || 'Group 4')}</td>
                  <td class="py-2.5 px-3"><span class="px-2 py-0.5 rounded text-[11px] font-bold uppercase ${u.role === 'admin' ? 'bg-amber-100 text-amber-900' : 'bg-emerald-100 text-emerald-900'}">${escapeHtml(u.role)}</span></td>
                </tr>
              `).join('')}
            </tbody>
          </table>
        </div>
      `;
    }

    function renderSettingsContent() {
      return `
        <div class="bg-white rounded-2xl border border-slate-200 p-6 shadow-sm max-w-3xl space-y-5">
          <div class="flex flex-wrap items-center justify-between gap-2 pb-3 border-b border-slate-100">
            <div>
              <h2 class="text-xl font-extrabold text-slate-900">Website, Gemini AI & Permanent Multi-Device Cloud</h2>
              <p class="text-xs text-slate-500 mt-0.5">Verify your Gemini API connection and bind your Firebase Cloud permanently across all devices.</p>
            </div>
            <span class="px-3 py-1 rounded-full text-xs font-extrabold ${fbReady ? 'bg-emerald-100 text-emerald-800' : 'bg-amber-100 text-amber-900'}">
              ${fbReady ? '● Cloud Connected & Synced' : '○ Cloud Not Linked Yet'}
            </span>
          </div>

          <div class="p-4 rounded-2xl bg-slate-50 border border-slate-200 space-y-3">
            <div class="flex items-center justify-between">
              <label class="text-xs font-extrabold uppercase text-indigo-950">1. Gemini AI API Key & Model Connection</label>
              <span class="text-xs font-bold ${store.geminiVerifiedStatus?.startsWith('Connected') ? 'text-emerald-700' : 'text-slate-500'}">
                ${escapeHtml(store.geminiVerifiedStatus || (store.geminiApiKey ? `Model: ${store.geminiModel}` : 'Not Verified'))}
              </span>
            </div>
            <div class="flex flex-col sm:flex-row gap-2">
              <input type="password" id="set-gemini-key" value="${escapeHtml(store.geminiApiKey || '')}" placeholder="Paste Gemini API Key" class="flex-1 px-4 py-2.5 rounded-xl border border-slate-300 bg-white text-sm" />
              <button type="button" id="btn-verify-gemini" class="px-4 py-2.5 rounded-xl bg-emerald-600 hover:bg-emerald-500 text-white text-xs font-extrabold shrink-0 shadow">
                Verify & Connect Gemini
              </button>
            </div>
            <p class="text-[11px] text-slate-500">
              Active Gemini Model: <strong class="text-indigo-950">${escapeHtml(store.geminiModel || 'gemini-2.5-flash')}</strong> • Verified keys automatically share across your Admin logins when Cloud Sync is linked.
            </p>
          </div>

          <div class="p-4 rounded-2xl bg-indigo-50/70 border border-indigo-200 space-y-3">
            <div class="font-extrabold text-sm text-indigo-950">2. Permanent Cross-Device Sync (Fixes Reset on Another Phone/PC)</div>
            <p class="text-xs text-indigo-900/90 leading-relaxed">
              Static HTML files on Netlify/GitHub need your free Firebase Web Config JSON so every new device loads your live cloud database instead of resetting to starter defaults:
            </p>
            <textarea id="set-firebase-json" rows="4" placeholder='{"apiKey":"AIza...","authDomain":"your-app.firebaseapp.com","projectId":"your-app","appId":"1:123..."}' class="w-full px-4 py-2.5 rounded-xl border border-indigo-300 bg-white text-xs font-mono">${escapeHtml(store.firebaseConfigStr || '')}</textarea>
            <div class="flex flex-wrap items-center justify-between gap-2 pt-1">
              <span class="text-[11px] text-indigo-800 font-semibold">
                Tip: After saving below, download the pre-configured <strong>index.html</strong> and upload it once to GitHub/Netlify so every device connects automatically!
              </span>
              <button type="button" id="btn-export-baked-html" class="px-3.5 py-2 rounded-xl bg-amber-400 hover:bg-amber-300 text-indigo-950 text-xs font-extrabold shadow">
                Download Permanent index.html
              </button>
            </div>
          </div>

          <div>
            <label class="block text-xs font-bold uppercase text-slate-600 mb-1">Top Banner Announcement</label>
            <input type="text" id="set-announcement" value="${escapeHtml(store.settings.announcement)}" class="w-full px-4 py-2.5 rounded-xl border border-slate-300 text-sm" />
          </div>
          <label class="flex items-center gap-3 text-sm font-bold">
            <input type="checkbox" id="set-allow-reg" ${store.settings.allowRegistration ? 'checked' : ''} class="w-4 h-4" />
            <span>Allow New Student Registrations</span>
          </label>
          <button id="btn-save-settings" class="px-6 py-3 rounded-xl bg-indigo-950 hover:bg-indigo-900 text-amber-300 text-sm font-extrabold shadow-lg">
            Save All & Sync Live Across Devices
          </button>
        </div>
      `;
    }

    function renderEditQuestionsModal() {
      const test = store.tests.find((t) => t.id === ui.editingTestId);
      if (!test) return '';
      return `
        <div class="fixed inset-0 bg-slate-950/75 z-50 flex items-center justify-center p-4">
          <div class="bg-white rounded-2xl max-w-4xl w-full max-h-[90vh] flex flex-col overflow-hidden shadow-2xl">
            <div class="bg-indigo-950 text-white px-5 py-4 flex items-center justify-between">
              <h2 class="font-extrabold">✏️ Live Edit Questions (${ui.editingQuestionsDraft.length} Qs) — Syncs to All Students</h2>
              <button id="btn-close-edit-modal" class="px-3 py-1 rounded-lg bg-white/10 text-xs font-bold">Close</button>
            </div>
            <div class="flex-1 overflow-y-auto p-5 space-y-4 custom-scrollbar">
              ${ui.editingQuestionsDraft.map((q, idx) => `
                <div class="p-4 rounded-xl border border-slate-200 space-y-2">
                  <div class="flex justify-between text-xs font-bold">
                    <span>Question ${idx + 1}</span>
                    <button data-deldraftq="${idx}" class="del-draft-q text-rose-600">Remove</button>
                  </div>
                  <textarea data-qfield="questionTa" data-qidx="${idx}" rows="2" class="draft-q-input w-full p-2 border rounded-lg text-xs">${escapeHtml(q.questionTa)}</textarea>
                  <textarea data-qfield="questionEn" data-qidx="${idx}" rows="2" class="draft-q-input w-full p-2 border rounded-lg text-xs">${escapeHtml(q.questionEn)}</textarea>
                  <div class="grid grid-cols-2 gap-2">
                    ${[0, 1, 2, 3].map((optIdx) => `
                      <div class="p-2 rounded border ${q.correctIndex === optIdx ? 'border-emerald-500 bg-emerald-50' : 'border-slate-200'}">
                        <button data-setcorrect="${idx}:${optIdx}" class="set-correct-btn text-[10px] font-bold mb-1 ${q.correctIndex === optIdx ? 'text-emerald-700' : 'text-slate-500'}">
                          (${['A', 'B', 'C', 'D'][optIdx]}) ${q.correctIndex === optIdx ? 'Correct ✓' : 'Set Correct'}
                        </button>
                        <input data-optlang="optionsTa" data-qidx="${idx}" data-optidx="${optIdx}" value="${escapeHtml(q.optionsTa[optIdx])}" class="draft-opt-input w-full p-1 border rounded text-xs mb-1" />
                        <input data-optlang="optionsEn" data-qidx="${idx}" data-optidx="${optIdx}" value="${escapeHtml(q.optionsEn[optIdx])}" class="draft-opt-input w-full p-1 border rounded text-xs" />
                      </div>
                    `).join('')}
                  </div>
                </div>
              `).join('')}
              <button id="btn-add-blank-q" class="w-full py-2.5 rounded-xl border-2 border-dashed border-indigo-300 text-indigo-950 font-bold text-xs">
                + Add New Question
              </button>
            </div>
            <div class="p-4 bg-slate-100 border-t flex justify-end gap-2">
              <button id="btn-save-edited-qs" class="px-5 py-2.5 rounded-xl bg-emerald-600 text-white text-xs font-extrabold shadow">
                Save & Update Live for All Students
              </button>
            </div>
          </div>
        </div>
      `;
    }

    // =========================================================================
    // 8. CORE RENDER & EVENT BINDING
    // =========================================================================
    function startExam(testId) {
      const test = store.tests.find((t) => t.id === testId);
      if (!test) return;
      ui.activeExam = test;
      ui.examCurrentIdx = 0;
      ui.examAnswers = {};
      ui.examMarked = {};
      ui.examLang = test.languageMode || 'bilingual';
      ui.examSecondsLeft = (Number(test.durationMinutes) || 15) * 60;
      ui.examStartedAt = Date.now();
      if (ui.examTimerHandle) clearInterval(ui.examTimerHandle);
      ui.examTimerHandle = setInterval(() => {
        ui.examSecondsLeft--;
        if (ui.examSecondsLeft <= 0) {
          finishExam();
        } else {
          const box = document.getElementById('exam-timer-box');
          if (box) {
            const m = Math.floor(ui.examSecondsLeft / 60);
            const s = ui.examSecondsLeft % 60;
            box.textContent = `⏱ ${String(m).padStart(2, '0')}:${String(s).padStart(2, '0')}`;
          }
        }
      }, 1000);
      pushNavState();
      render();
    }

    async function finishExam() {
      if (ui.examTimerHandle) clearInterval(ui.examTimerHandle);
      const test = ui.activeExam;
      if (!test) return;
      const qs = test.questions || [];
      let score = 0;
      qs.forEach((q, idx) => {
        if (ui.examAnswers[idx] === q.correctIndex) score++;
      });
      const attempt = {
        id: `att_${Date.now()}`,
        testId: test.id,
        testTitle: test.title,
        testSnapshot: test,
        userEmail: ui.currentUser.email,
        userName: ui.currentUser.fullName,
        answers: { ...ui.examAnswers },
        score,
        totalQuestions: qs.length,
        accuracy: qs.length > 0 ? Math.round((score / qs.length) * 100) : 0,
        timeTakenSeconds: Math.max(1, Math.round((Date.now() - ui.examStartedAt) / 1000)),
        submittedAt: Date.now()
      };
      store.attempts.unshift(attempt);
      persistStore();
      await syncDocToCloud('attempts', attempt.id, attempt);
      ui.activeExam = null;
      ui.reviewAttempt = attempt;
      pushNavState();
      render();
    }

    function render() {
      const root = document.getElementById('app');
      let html = '';
      if (!ui.currentUser) {
        html = renderLoginView();
      } else if (ui.activeExam) {
        html = renderCBTExamView();
      } else if (ui.reviewAttempt) {
        html = renderReviewView();
      } else {
        html = renderMainPortal();
      }

      if (ui.toast) {
        html += `
          <div class="fixed bottom-5 right-5 z-50 px-4 py-3 rounded-xl shadow-xl text-white text-xs sm:text-sm font-bold ${ui.toast.type === 'error' ? 'bg-rose-600' : 'bg-emerald-700'}">
            ${escapeHtml(ui.toast.msg)}
          </div>
        `;
      }

      root.innerHTML = html;
      bindEvents();
    }

    function bindEvents() {
      // Auth mode tabs
      document.querySelectorAll('.auth-tab-btn').forEach((btn) => {
        btn.onclick = () => {
          ui.authMode = btn.dataset.authmode;
          ui.authError = '';
          pushNavState();
          render();
        };
      });

      // Auth Form Submit
      const authForm = document.getElementById('auth-form');
      if (authForm) {
        authForm.onsubmit = async (e) => {
          e.preventDefault();
          const email = document.getElementById('auth-email').value.trim().toLowerCase();
          const password = document.getElementById('auth-password').value;

          if (ui.authMode === 'login' || ui.authMode === 'admin-login') {
            if (email === MASTER_ADMIN_EMAIL) {
              if (password !== MASTER_ADMIN_PASSWORD) {
                ui.authError = 'Incorrect Master Admin password.';
                render();
                return;
              }
              const adminUser = store.users.find((u) => u.email === MASTER_ADMIN_EMAIL) || {
                id: 'parthibhanpmec_gmail_com',
                email: MASTER_ADMIN_EMAIL,
                password: MASTER_ADMIN_PASSWORD,
                fullName: 'Parthibhan (Chief Admin)',
                targetExam: 'All TNPSC Groups',
                preferredLanguage: 'bilingual',
                role: 'admin',
                joinedAt: Date.now()
              };
              ui.currentUser = adminUser;
              ui.activeTab = 'dashboard';
              pushNavState();
              showToast('Welcome Master Admin Parthibhan!');
              render();
              return;
            }

            if (ui.authMode === 'admin-login') {
              ui.authError = 'Unauthorized Admin Email ID.';
              render();
              return;
            }

            const found = store.users.find((u) => u.email === email);
            if (!found) {
              ui.authError = 'Email ID not found. Please Register first.';
              render();
              return;
            }
            if (found.password !== password) {
              ui.authError = 'Incorrect password.';
              render();
              return;
            }
            ui.currentUser = found;
            ui.activeTab = 'dashboard';
            pushNavState();
            showToast(`Welcome back, ${found.fullName}!`);
            render();
          } else {
            if (email === MASTER_ADMIN_EMAIL) {
              ui.authError = 'Reserved Admin Email. Use Admin Login tab.';
              render();
              return;
            }
            if (!store.settings.allowRegistration) {
              ui.authError = 'Registration is paused by Admin.';
              render();
              return;
            }
            if (store.users.some((u) => u.email === email)) {
              ui.authError = 'Email already registered. Please Login.';
              render();
              return;
            }
            const newUser = {
              id: email.replace(/[^a-z0-9]/g, '_'),
              email,
              password,
              fullName: document.getElementById('auth-name').value.trim(),
              targetExam: document.getElementById('auth-target').value,
              preferredLanguage: document.getElementById('auth-lang').value,
              role: 'student',
              joinedAt: Date.now()
            };
            store.users.push(newUser);
            persistStore();
            await syncDocToCloud('users', newUser.id, newUser);
            ui.currentUser = newUser;
            ui.activeTab = 'dashboard';
            pushNavState();
            showToast('Registration complete!');
            render();
          }
        };
      }

      // Logout
      const logoutBtn = document.getElementById('btn-logout');
      if (logoutBtn) {
        logoutBtn.onclick = () => {
          if (ui.examTimerHandle) clearInterval(ui.examTimerHandle);
          ui.currentUser = null;
          ui.activeExam = null;
          ui.reviewAttempt = null;
          ui.editingTestId = null;
          ui.authMode = 'login';
          pushNavState();
          render();
        };
      }

      // Nav tabs
      document.querySelectorAll('.nav-tab-btn').forEach((btn) => {
        btn.onclick = () => {
          ui.activeTab = btn.dataset.navtab;
          ui.activeExam = null;
          ui.reviewAttempt = null;
          pushNavState();
          render();
        };
      });

      // Start test
      document.querySelectorAll('.start-test-btn').forEach((btn) => {
        btn.onclick = () => startExam(btn.dataset.starttest);
      });

      // Edit test questions modal
      document.querySelectorAll('.edit-test-btn').forEach((btn) => {
        btn.onclick = () => {
          const t = store.tests.find((x) => x.id === btn.dataset.edittest);
          if (!t) return;
          ui.editingTestId = t.id;
          ui.editingQuestionsDraft = (t.questions || []).map((q) => ({
            ...q,
            optionsTa: [...(q.optionsTa || ['', '', '', ''])],
            optionsEn: [...(q.optionsEn || ['', '', '', ''])]
          }));
          pushNavState();
          render();
        };
      });

      const closeEditBtn = document.getElementById('btn-close-edit-modal');
      if (closeEditBtn) closeEditBtn.onclick = () => { ui.editingTestId = null; pushNavState(); render(); };

      document.querySelectorAll('.draft-q-input').forEach((el) => {
        el.oninput = () => {
          ui.editingQuestionsDraft[Number(el.dataset.qidx)][el.dataset.qfield] = el.value;
        };
      });

      document.querySelectorAll('.draft-opt-input').forEach((el) => {
        el.oninput = () => {
          ui.editingQuestionsDraft[Number(el.dataset.qidx)][el.dataset.optlang][Number(el.dataset.optidx)] = el.value;
        };
      });

      document.querySelectorAll('.set-correct-btn').forEach((btn) => {
        btn.onclick = () => {
          const [qIdx, optIdx] = btn.dataset.setcorrect.split(':').map(Number);
          ui.editingQuestionsDraft[qIdx].correctIndex = optIdx;
          render();
        };
      });

      document.querySelectorAll('.del-draft-q').forEach((btn) => {
        btn.onclick = () => {
          ui.editingQuestionsDraft.splice(Number(btn.dataset.deldraftq), 1);
          render();
        };
      });

      const addBlankQBtn = document.getElementById('btn-add-blank-q');
      if (addBlankQBtn) {
        addBlankQBtn.onclick = () => {
          ui.editingQuestionsDraft.push({
            id: `q_${Date.now()}`,
            questionTa: 'புதிய கேள்வி',
            questionEn: 'New Question',
            optionsTa: ['A', 'B', 'C', 'D'],
            optionsEn: ['A', 'B', 'C', 'D'],
            correctIndex: 0,
            explanationTa: '',
            explanationEn: ''
          });
          render();
        };
      }

      const saveEditedQsBtn = document.getElementById('btn-save-edited-qs');
      if (saveEditedQsBtn) {
        saveEditedQsBtn.onclick = async () => {
          const tIdx = store.tests.findIndex((x) => x.id === ui.editingTestId);
          if (tIdx !== -1) {
            store.tests[tIdx].questions = ui.editingQuestionsDraft;
            persistStore();
            await syncTestToCloudLive(store.tests[tIdx]);
          }
          ui.editingTestId = null;
          pushNavState();
          showToast('Questions updated & synced live across all student devices!');
          render();
        };
      }

      // Move Live to Folder
      document.querySelectorAll('.move-folder-btn').forEach((btn) => {
        btn.onclick = async () => {
          const t = store.tests.find((x) => x.id === btn.dataset.movetofolder);
          if (!t) return;
          t.status = 'folder';
          t.folderId = t.folderId || store.folders[0]?.id;
          persistStore();
          await syncTestToCloudLive(t);
          showToast('Live test completed & moved to Folder!');
          render();
        };
      });

      // Go Live
      document.querySelectorAll('.go-live-btn').forEach((btn) => {
        btn.onclick = async () => {
          const t = store.tests.find((x) => x.id === btn.dataset.golive);
          if (!t) return;
          t.status = 'live';
          persistStore();
          await syncTestToCloudLive(t);
          showToast('Test pushed to Live Exam Hall!');
          render();
        };
      });

      // Delete test
      document.querySelectorAll('.del-test-btn').forEach((btn) => {
        btn.onclick = async () => {
          const id = btn.dataset.deltest;
          store.tests = store.tests.filter((x) => x.id !== id);
          persistStore();
          await deleteDocFromCloud('tests', id);
          showToast('Test deleted.');
          render();
        };
      });

      // Folder selection & creation
      document.querySelectorAll('.sel-folder-btn').forEach((btn) => {
        btn.onclick = () => {
          ui.selectedFolderId = btn.dataset.selfolder;
          pushNavState();
          render();
        };
      });

      const createFolderBtn = document.getElementById('btn-create-folder');
      if (createFolderBtn) {
        createFolderBtn.onclick = async () => {
          const name = document.getElementById('new-folder-name').value.trim();
          if (!name) return;
          const folder = { id: `folder_${Date.now()}`, name, description: 'TNPSC Practice Folder', createdAt: Date.now() };
          store.folders.push(folder);
          ui.selectedFolderId = folder.id;
          persistStore();
          await syncDocToCloud('folders', folder.id, folder);
          showToast('Folder created!');
          render();
        };
      }

      // AI Builder Controls
      document.querySelectorAll('.ai-source-btn').forEach((btn) => {
        btn.onclick = () => { ui.aiSourceTab = btn.dataset.aisource; render(); };
      });

      const presetBtn = document.getElementById('btn-preset-10th-l5');
      if (presetBtn) {
        presetBtn.onclick = () => {
          ui.aiClass = 'Class 10';
          ui.aiSubject = 'Social Science';
          ui.aiLesson = SCERT_DATA['Class 10']['Social Science'][4];
          render();
        };
      }

      const aiClassEl = document.getElementById('ai-class');
      if (aiClassEl) {
        aiClassEl.onchange = () => {
          ui.aiClass = aiClassEl.value;
          ui.aiSubject = Object.keys(SCERT_DATA[ui.aiClass])[0];
          ui.aiLesson = SCERT_DATA[ui.aiClass][ui.aiSubject][0];
          render();
        };
      }

      const aiSubEl = document.getElementById('ai-subject');
      if (aiSubEl) {
        aiSubEl.onchange = () => {
          ui.aiSubject = aiSubEl.value;
          ui.aiLesson = SCERT_DATA[ui.aiClass][ui.aiSubject][0];
          render();
        };
      }

      const aiLesEl = document.getElementById('ai-lesson');
      if (aiLesEl) aiLesEl.onchange = () => { ui.aiLesson = aiLesEl.value; };

      const aiPdfInput = document.getElementById('ai-pdf-input');
      if (aiPdfInput) {
        aiPdfInput.onchange = async (e) => {
          const file = e.target.files?.[0];
          if (!file) return;
          ui.aiPdfName = file.name;
          if (file.name.toLowerCase().endsWith('.pdf') && window.pdfjsLib) {
            const buf = await file.arrayBuffer();
            const pdf = await window.pdfjsLib.getDocument({ data: buf }).promise;
            let txt = '';
            for (let i = 1; i <= Math.min(pdf.numPages, 30); i++) {
              const p = await pdf.getPage(i);
              const c = await p.getTextContent();
              txt += c.items.map((it) => it.str).join(' ') + '\n';
            }
            ui.aiPdfText = txt;
          } else {
            ui.aiPdfText = await file.text();
          }
          showToast(`Loaded ${file.name}`);
          render();
        };
      }

      const genAiBtn = document.getElementById('btn-generate-ai');
      if (genAiBtn) {
        genAiBtn.onclick = async () => {
          const langMode = document.getElementById('ai-lang-mode').value;
          const total = Math.min(200, Math.max(1, Number(document.getElementById('ai-q-count').value) || 10));
          const target = document.getElementById('ai-exam-target').value;
          ui.aiLangMode = langMode;
          ui.aiQuestionCount = total;
          ui.aiExamTarget = target;

          let src = '';
          if (ui.aiSourceTab === 'scert') {
            src = `SCERT Tamil Nadu ${ui.aiClass} ${ui.aiSubject} - ${ui.aiLesson}`;
            ui.aiTestTitle = `SCERT ${ui.aiClass}: ${ui.aiLesson.split('(')[0].trim()}`;
          } else if (ui.aiSourceTab === 'topic') {
            ui.aiCustomTopic = document.getElementById('ai-custom-topic').value;
            src = ui.aiCustomTopic;
            ui.aiTestTitle = `TNPSC Practice: ${src.slice(0, 50)}`;
          } else {
            src = ui.aiPdfText.slice(0, 18000);
            ui.aiTestTitle = `PDF Test: ${ui.aiPdfName}`;
          }

          if (!src.trim()) {
            showToast('Please select a lesson, topic, or PDF first.', 'error');
            return;
          }

          ui.aiGenerating = true;
          ui.aiProgress = { current: 0, total };
          ui.aiGeneratedQuestions = [];
          render();

          try {
            let acc = [];
            while (acc.length < total) {
              const batch = Math.min(20, total - acc.length);
              const res = await generateBatchFromGemini(src, langMode, batch, target, acc.map((x) => x.questionEn.slice(0, 80)));
              acc = acc.concat(res);
              ui.aiGeneratedQuestions = acc;
              ui.aiProgress = { current: acc.length, total };
              render();
              if (res.length === 0) break;
            }
            showToast(`Generated ${acc.length} mingled TNPSC questions!`);
          } catch (err) {
            if (err.message === 'MISSING_API_KEY') {
              showToast('Please enter & verify your Gemini API Key in Site & API Controls first!', 'error');
            } else {
              showToast('AI generation error. Check API key or quota.', 'error');
            }
          } finally {
            ui.aiGenerating = false;
            render();
          }
        };
      }

      const reshuffleBtn = document.getElementById('btn-reshuffle-ai');
      if (reshuffleBtn) {
        reshuffleBtn.onclick = () => {
          ui.aiGeneratedQuestions = ui.aiGeneratedQuestions.map((q, i) => shuffleQuestionOptions(q, i % 4));
          showToast('Re-mingled options across (A), (B), (C), and (D)!');
          render();
        };
      }

      const publishHandler = async (status) => {
        const title = document.getElementById('pub-title')?.value.trim() || ui.aiTestTitle || 'TNPSC AI Test';
        const folderId = document.getElementById('pub-folder')?.value || store.folders[0]?.id;
        const newTest = {
          id: `test_${Date.now()}`,
          title,
          topic: ui.aiTestTitle,
          examTarget: ui.aiExamTarget,
          languageMode: ui.aiLangMode,
          durationMinutes: Math.max(10, Math.ceil(ui.aiGeneratedQuestions.length * 0.9)),
          status,
          folderId,
          questions: ui.aiGeneratedQuestions,
          createdBy: ui.currentUser.fullName,
          createdAt: Date.now()
        };
        store.tests.unshift(newTest);
        persistStore();
        await syncTestToCloudLive(newTest);
        ui.aiGeneratedQuestions = [];
        ui.activeTab = status === 'live' ? 'live-tests' : 'folders';
        pushNavState();
        showToast(status === 'live' ? 'Launched LIVE & synced to all students!' : 'Added to Folder & synced live!');
        render();
      };

      const pubLiveBtn = document.getElementById('btn-pub-live');
      if (pubLiveBtn) pubLiveBtn.onclick = () => publishHandler('live');

      const pubFolderBtn = document.getElementById('btn-pub-folder');
      if (pubFolderBtn) pubFolderBtn.onclick = () => publishHandler('folder');

      const instantPracticeBtn = document.getElementById('btn-start-instant-practice');
      if (instantPracticeBtn) {
        instantPracticeBtn.onclick = () => {
          const temp = {
            id: `prac_${Date.now()}`,
            title: ui.aiTestTitle || 'AI Self-Practice',
            languageMode: ui.aiLangMode,
            durationMinutes: Math.max(10, Math.ceil(ui.aiGeneratedQuestions.length * 0.9)),
            questions: ui.aiGeneratedQuestions
          };
          store.tests.unshift(temp);
          startExam(temp.id);
        };
      }

      // Settings Save, Gemini Key Verifier & Permanent HTML Exporter
      const verifyGeminiBtn = document.getElementById('btn-verify-gemini');
      if (verifyGeminiBtn) {
        verifyGeminiBtn.onclick = async () => {
          const keyInput = document.getElementById('set-gemini-key').value.trim();
          verifyGeminiBtn.disabled = true;
          verifyGeminiBtn.textContent = 'Verifying with Google...';
          const result = await verifyGeminiApiKeyAndModel(keyInput);
          verifyGeminiBtn.disabled = false;
          verifyGeminiBtn.textContent = 'Verify & Connect Gemini';

          if (result.ok) {
            store.geminiApiKey = keyInput;
            store.geminiModel = result.model;
            store.geminiVerifiedStatus = `Connected (${result.model})`;
            persistStore();
            if (db && fbReady) {
              await syncDocToCloud('settings', 'global', {
                sharedGeminiApiKey: keyInput,
                sharedGeminiModel: result.model
              });
            }
            showToast(`Verified! Connected to ${result.model}`);
          } else {
            store.geminiVerifiedStatus = 'Verification Failed';
            showToast(result.error, 'error');
          }
          render();
        };
      }

      const exportBakedBtn = document.getElementById('btn-export-baked-html');
      if (exportBakedBtn) {
        exportBakedBtn.onclick = () => {
          const keyVal = document.getElementById('set-gemini-key')?.value.trim() || store.geminiApiKey || '';
          const fbVal = document.getElementById('set-firebase-json')?.value.trim() || store.firebaseConfigStr || '';
          let parsedFb = null;
          if (fbVal) {
            try {
              parsedFb = JSON.parse(fbVal);
            } catch (_) {
              showToast('Please check your Firebase JSON format before exporting.', 'error');
              return;
            }
          }
          let fullHtml = '<!DOCTYPE html>\n' + document.documentElement.outerHTML;
          fullHtml = fullHtml
            .replace(/const EMBEDDED_FIREBASE_CONFIG = [^;]+;/, `const EMBEDDED_FIREBASE_CONFIG = ${JSON.stringify(parsedFb)};`)
            .replace(/const EMBEDDED_GEMINI_API_KEY = [^;]+;/, `const EMBEDDED_GEMINI_API_KEY = ${JSON.stringify(keyVal)};`)
            .replace(/const EMBEDDED_GEMINI_MODEL = [^;]+;/, `const EMBEDDED_GEMINI_MODEL = ${JSON.stringify(store.geminiModel || 'gemini-2.5-flash')};`);

          const blob = new Blob([fullHtml], { type: 'text/html;charset=utf-8' });
          const url = URL.createObjectURL(blob);
          const a = document.createElement('a');
          a.href = url;
          a.download = 'index.html';
          a.click();
          URL.revokeObjectURL(url);
          showToast('Downloaded permanent index.html! Upload it to GitHub/Netlify.');
        };
      }

      const saveSettingsBtn = document.getElementById('btn-save-settings');
      if (saveSettingsBtn) {
        saveSettingsBtn.onclick = async () => {
          store.settings.announcement = document.getElementById('set-announcement').value;
          store.settings.allowRegistration = document.getElementById('set-allow-reg').checked;
          store.geminiApiKey = document.getElementById('set-gemini-key').value.trim();
          const fbStr = document.getElementById('set-firebase-json').value.trim();
          store.firebaseConfigStr = fbStr;
          persistStore();

          let connectedNow = fbReady;
          if (fbStr && !fbReady) {
            connectedNow = await connectCloudFirebase();
          }

          if (db && connectedNow) {
            const existingCloudTests = await getDoc(doc(db, 'artifacts', appId, 'public', 'data', 'settings', 'global'));
            await syncDocToCloud('settings', 'global', {
              ...store.settings,
              sharedGeminiApiKey: store.geminiApiKey,
              sharedGeminiModel: store.geminiModel,
              cloudInitialized: true,
              testsInitialized: true
            });

            if (!existingCloudTests.exists() || !existingCloudTests.data().testsInitialized) {
              for (const f of store.folders) await syncDocToCloud('folders', f.id, f);
              for (const t of store.tests) await syncTestToCloudLive(t);
              for (const u of store.users) await syncDocToCloud('users', u.id, u);
            }
            showToast('Connected to Cloud & Synced Live across all devices!');
          } else {
            showToast('Settings saved locally!');
          }
          render();
        };
      }

      // CBT Exam Player Events
      document.querySelectorAll('.exam-lang-btn').forEach((btn) => {
        btn.onclick = () => { ui.examLang = btn.dataset.examlang; render(); };
      });
      document.querySelectorAll('.exam-opt-btn').forEach((btn) => {
        btn.onclick = () => { ui.examAnswers[ui.examCurrentIdx] = Number(btn.dataset.optidx); render(); };
      });
      document.querySelectorAll('.q-jump-btn').forEach((btn) => {
        btn.onclick = () => { ui.examCurrentIdx = Number(btn.dataset.qjump); render(); };
      });
      const markBtn = document.getElementById('btn-mark-review');
      if (markBtn) markBtn.onclick = () => { ui.examMarked[ui.examCurrentIdx] = !ui.examMarked[ui.examCurrentIdx]; render(); };

      const prevQBtn = document.getElementById('btn-prev-q');
      if (prevQBtn) prevQBtn.onclick = () => { ui.examCurrentIdx = Math.max(0, ui.examCurrentIdx - 1); render(); };

      const clearQBtn = document.getElementById('btn-clear-q');
      if (clearQBtn) clearQBtn.onclick = () => { delete ui.examAnswers[ui.examCurrentIdx]; render(); };

      const nextQBtn = document.getElementById('btn-next-q');
      if (nextQBtn) {
        nextQBtn.onclick = () => {
          if (ui.examCurrentIdx < (ui.activeExam.questions?.length || 1) - 1) {
            ui.examCurrentIdx++;
            render();
          } else {
            finishExam();
          }
        };
      }

      const submitExamBtn = document.getElementById('btn-submit-exam');
      if (submitExamBtn) submitExamBtn.onclick = finishExam;

      const exitExamBtn = document.getElementById('btn-exit-exam');
      if (exitExamBtn) {
        exitExamBtn.onclick = () => {
          if (ui.examTimerHandle) clearInterval(ui.examTimerHandle);
          ui.activeExam = null;
          pushNavState();
          render();
        };
      }

      const backDashBtn = document.getElementById('btn-back-dashboard');
      if (backDashBtn) backDashBtn.onclick = () => { ui.reviewAttempt = null; pushNavState(); render(); };
    }

    // Initial Boot & History State Seed
    pushNavState(true);
    render();
  </script>
</body>
</html>
