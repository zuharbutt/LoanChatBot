# 📖 Loan Application Chatbot - User Guide

## 🚀 How to Save and Resume Your Application

### **Automatic Saves (Checkpoints)**
Your application is automatically saved at 3 points:

1. **Checkpoint C1** - After Personal Information (Name, CNIC, Contact, etc.)
2. **Checkpoint C2** - After Financial Information (Income, Bills, Previous Loans)
3. **Complete** - After References and Images

### **How to Resume a Saved Application**

When you start the application form, you'll be asked:
```
Do you want to resume an existing application? (yes/no):
```

**To Resume:**
1. Type: `yes`
2. Enter your **CNIC** (13 digits): `1234567890123`
3. You'll see a list of your saved applications:
   ```
   Found 2 saved application(s):
     1. Application ID: 3743
     2. Application ID: 4521
   Select application number to resume (0 to start new):
   ```
4. Enter the number (1 or 2) to resume that application
5. The form will **skip already completed sections** and continue from where you left off!

**To Start New:**
- Type: `no` at the resume prompt
- OR select `0` when shown the list

---

## 📝 Input Requirements (NOW CASE INSENSITIVE!)

### **Employment Status** - You can now type in any case:
- `salaried` or `Salaried` or `SALARIED`
- `self-employed` or `Self-Employed`
- `retired` or `Retired`
- `unemployed` or `Unemployed`

### **Marital Status** - Any case works:
- `single`, `married`, `divorced`, `widowed`

### **Gender** - Any case works:
- `male`, `female`, `other`

### **Previous Loans**:
- Active status: Type `yes` or `no`
- Total amount: **Digits only** (no commas): `500000` ✓ NOT `500,000` ✗
- Bank name: Any text
- Category: Must be exactly `Car`, `Home`, or `Bike`
- Add more loans: Type `yes` to add another, `no` to finish

### **CNIC**:
- Exactly **13 digits**, no dashes
- Example: `3520112345678`

### **Dates** (CNIC Expiry, Reference Issue Date):
- Format: `DD-MM-YYYY`
- Example: `15-12-2030`

### **Phone Numbers**:
- 7-15 digits only
- Example: `03001234567`

### **Email**:
- Must have `@` and `.`
- Example: `user@example.com`

---

## 🎯 Complete Application Flow

```
1. Run Chatbot.exe
2. Type: a              → See loan options
3. Type: home loan      → View home loan details
4. Select item: 1       → View installment schedule
5. Press: q             → Start application form

--- RESUME OR START NEW ---
6. Resume? no           → Start new (or yes to resume)

--- PERSONAL INFORMATION (C1) ---
7. Fill personal details
   ✓ CHECKPOINT C1 SAVED

--- FINANCIAL INFORMATION (C2) ---
8. Enter income and bills (digits only!)
9. Add previous loans (can add multiple)
   ✓ CHECKPOINT C2 SAVED

--- REFERENCES & IMAGES (C3) ---
10. Enter 2 references (5 fields each)
11. Enter 4 image paths
    ✓ APPLICATION COMPLETE

12. Review summary
13. Confirm: yes        → Saves to applications.txt
```

---

## 💾 Where is Data Saved?

- **File**: `applications.txt` (in the chatbot folder)
- **Images**: `data/<ApplicationID>/` folder
- **Format**: Each application is one line with `#` separators

---

## ⚡ Quick Tips

1. **Made a mistake?** 
   - The form validates as you type
   - You'll be asked to re-enter if invalid

2. **Need to stop midway?**
   - Close the program anytime
   - Your last checkpoint is saved
   - Resume using your Application ID + CNIC

3. **Forgot your Application ID?**
   - Open `applications.txt`
   - First column is your Application ID
   - Search by your CNIC (column 7)

4. **Multiple Previous Loans?**
   - Answer `yes` when asked "Add another previous loan?"
   - Keep adding until done, then type `no`

5. **Numeric Fields Must Be Digits Only:**
   - ✓ `1500000` (correct)
   - ✗ `1,500,000` (wrong - has comma)
   - ✗ `1500000 PKR` (wrong - has letters)

---

## 🔍 Example Session

```
You: a
Chatbot: Available loans...

You: home loan
[Schedule displays]

Press 'q' to apply: q

Do you want to resume? no
Application ID: 5432

Full Name: Ahmed Khan
Father's Name: Saleem Khan
...
Employment status: salaried    ← Case insensitive now!
...
Number of dependents: 3

[Checkpoint C1 SAVED]

Annual Income: 1500000         ← No commas!
...

Have you taken loan previously? yes
  Loan #1
  Active? yes
  Total: 500000
  Returned: 300000
  Due: 200000
  Bank: HBL
  Category: Home
  Add another? yes

  Loan #2
  Active: no
  ...
  Add another? no

[Checkpoint C2 SAVED]

Reference 1:
  Name: ...
  
[APPLICATION COMPLETE]

Submit? yes
✓ Saved to applications.txt
```

---

## 🆘 Troubleshooting

**Problem**: "Employment status validation fails"
**Solution**: Now fixed! Use any case: `salaried`, `Salaried`, `SALARIED` all work

**Problem**: "No matching function for to_string"
**Solution**: Already fixed in latest version

**Problem**: "Cannot input comma in numbers"
**Solution**: This is correct! Enter `1500000` not `1,500,000`

**Problem**: "How to find my saved application?"
**Solution**: When resuming, enter your CNIC and you'll see all your saved apps

---

**Need Help?** The chatbot validates your input and shows error messages to guide you!
