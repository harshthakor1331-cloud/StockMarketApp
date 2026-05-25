# How to Generate PDF Documentation

## Option 1: Using VS Code (Recommended)

1. Install the **"Markdown PDF"** extension in VS Code
   - Open Extensions (Ctrl+Shift+X)
   - Search for "Markdown PDF"
   - Install the extension by yzane

2. Open `DOCUMENTATION.md` in VS Code

3. Right-click in the editor and select:
   - "Markdown PDF: Export (pdf)"

4. The PDF will be generated in the same folder

---

## Option 2: Using Pandoc (Command Line)

1. Install Pandoc:
   - Windows: Download from https://pandoc.org/installing.html
   - Linux: `sudo apt install pandoc texlive-latex-base`
   - macOS: `brew install pandoc`

2. Run command:
   ```
   pandoc DOCUMENTATION.md -o TradePro_Documentation.pdf
   ```

---

## Option 3: Online Converter

1. Go to https://www.markdowntopdf.com/
2. Upload or paste the content of `DOCUMENTATION.md`
3. Click "Convert to PDF"
4. Download the generated PDF

---

## Option 4: Using GitHub

1. Push the project to GitHub
2. View `DOCUMENTATION.md` on GitHub
3. Use browser's Print function (Ctrl+P)
4. Select "Save as PDF"

---

## Option 5: Using Chrome/Edge Browser

1. Open `DOCUMENTATION.md` in VS Code
2. Use "Markdown Preview" (Ctrl+Shift+V)
3. Right-click → "Open Preview to the Side"
4. In preview, right-click → "Print"
5. Select "Save as PDF" as destination

