const firebaseConfig = {
  apiKey: "AIzaSyCg2-3-6dpFgGICKja66jb9XfskZWpzw9k",
  authDomain: "ecommercedb-6410f.firebaseapp.com",
  projectId: "ecommercedb-6410f",
  storageBucket: "ecommercedb-6410f.firebasestorage.app",
  messagingSenderId: "786659573429",
  appId: "1:786659573429:web:14f98b0e32b5569914c8fc",
  measurementId: "G-1QSK4VKDQW"
};

// Initialize Firebase
const app = initializeApp(firebaseConfig);
const analytics = getAnalytics(app);