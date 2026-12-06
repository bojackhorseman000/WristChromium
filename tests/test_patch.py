import sys
from pathlib import Path
import unittest
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from patch import transform, MARK, HOOK

SNIPPET = '    ' + MARK + '\n    private void installWristControls() {}\n'
FIXTURE = '''public class ChromeTabbedActivity extends ChromeActivity {
    @Override
    public void onResumeWithNative() {
        if (true) {
            start();
        }
        super.onResumeWithNative();
    }
    private void other() {}
}
'''
class PatchTests(unittest.TestCase):
    def test_hook(self):
        out = transform(FIXTURE, SNIPPET)
        self.assertIn('super.onResumeWithNative();\n        ' + HOOK, out)
        self.assertIn(MARK, out)
    def test_idempotent(self):
        out = transform(FIXTURE, SNIPPET)
        self.assertEqual(out, transform(out, SNIPPET))
    def test_bad_anchor(self):
        with self.assertRaises(ValueError): transform(FIXTURE.replace('super.onResumeWithNative();', 'start();'), SNIPPET)
    def test_missing_method(self):
        with self.assertRaises(ValueError): transform('class Example {}', SNIPPET)
    def test_partial(self):
        with self.assertRaises(ValueError): transform(FIXTURE + MARK, SNIPPET)
if __name__ == '__main__': unittest.main()
