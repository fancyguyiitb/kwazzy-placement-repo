# Why are Strings Immutable in Java?

## Short answer (say this first in an interview)
A `String` object can never change after it is created. Java's designers made it immutable for four main reasons:
1. **String Constant Pool:** many variables can safely share one string object, which saves memory.
2. **Security:** strings hold file paths, URLs, class names, DB credentials and so on. A string that has already been validated can't be changed afterwards.
3. **Thread safety:** strings can be shared between threads without any synchronization.
4. **Hashcode caching:** the hash is computed once and reused, which makes strings fast, reliable `HashMap`/`HashSet` keys.

---

## What "immutable" means

```java
String s = "hello";
s.concat(" world");        // creates a NEW string, the result is thrown away
System.out.println(s);     // hello

s = s.concat(" world");    // s now points to a NEW object
System.out.println(s);     // hello world
```
The **object** `"hello"` never changed. Only the **reference** `s` was moved to point at a new object. Every method that looks like it modifies a string (`concat`, `toUpperCase`, `replace`, `substring`, `trim`, ...) returns a **new** `String`.

```
Before:  s ──► "hello"
After:   s ──► "hello world"      "hello" is still in the pool, unchanged
```

---

## Reasons in detail

### 1. String Constant Pool (memory efficiency)
String literals are stored in a special area of the heap called the **String Pool**. If the same literal appears again, Java reuses the existing object instead of creating a new one.

```java
String a = "java";
String b = "java";
System.out.println(a == b);   // true: same object in the pool
```
This sharing is **only safe because strings are immutable**. If `a` could change the object, `b` would silently change too:
```
a ──┐
    ├──► "java"      if a could change this to "jaxa", b would see "jaxa" too
b ──┘
```

### 2. Security
Strings are used for sensitive values everywhere: file paths, network hosts and ports, DB connection URLs, usernames, and class names passed to the class loader.

```java
void openFile(String path) {
    if (!isAllowed(path)) throw new SecurityException();
    // if String were mutable, another reference could change `path` to
    // "/etc/passwd" right here, AFTER the check but BEFORE it's used
    readFile(path);
}
```
With immutable strings, **the value you validated is guaranteed to be the value you use**. This rules out an attack where someone changes a value between the check and its use.

The same guarantee protects **class loading**. `Class.forName("com.bank.SafeClass")` can't be tricked into loading a different class by changing the string halfway through.

### 3. Thread safety
An immutable object's state can't change, so there are **no race conditions** when several threads read it. Strings can be shared across threads freely, with no `synchronized` blocks or locks.

### 4. Hashcode caching (fast HashMap keys)
`String` stores its hash code in a private `hash` field the first time `hashCode()` is called, and returns the stored value on later calls.

```java
Map<String, Integer> map = new HashMap<>();
map.put("key", 1);
```
- **Fast:** the hash is computed once, not on every lookup.
- **Correct:** if a key could change after being inserted, its hash would change, and the entry would be stuck in the wrong bucket where it could never be found again. Immutability guarantees that a key's hash stays the same.

---

## How Java enforces it
Looking at the `String` source:

```java
public final class String implements java.io.Serializable, Comparable<String>, CharSequence {
    private final byte[] value;   // char[] before Java 9
    private int hash;             // cached hash code
    ...
}
```

| Mechanism | Why it matters |
|---|---|
| Class is **`final`** | No subclass can override methods to add mutating behavior |
| `value` is **`private`** | Code outside the class can't reach the internal array |
| `value` is **`final`** | The reference can't be pointed at another array |
| **No setter methods** | Nothing in the public API modifies `value` |
| **Defensive copies** | Constructors copy the input array, and `toCharArray()` returns a copy, so no one else holds a reference to the internal array |
| Methods return **new objects** | `concat`, `replace` and so on create new strings instead of changing this one |

---

## Downside and how to work around it
Every change creates a new object, so building a string in a loop is **O(n²)** and creates a lot of garbage:

```java
String s = "";
for (int i = 0; i < 10000; i++)
    s += i;               // a new String on every iteration
```
Use a **mutable** builder instead:

```java
StringBuilder sb = new StringBuilder();
for (int i = 0; i < 10000; i++)
    sb.append(i);         // modifies one internal buffer
String s = sb.toString();
```

| | `String` | `StringBuilder` | `StringBuffer` |
|---|---|---|---|
| Mutable | No | Yes | Yes |
| Thread safe | Yes (immutable) | No | Yes (synchronized methods) |
| Speed for repeated changes | Slow | **Fastest** | Slower than Builder |
| Use when | Fixed values, map keys | Building strings in one thread | Building strings shared across threads (rare) |

---

## Common follow-up questions

**Q: `String s1 = "abc"` vs `String s2 = new String("abc")`?**
`s1` points to the pooled literal. `new String(...)` always creates a **new heap object**, even though `"abc"` is already in the pool. So `s1 == s2` is `false`, but `s1.equals(s2)` is `true`. `s2.intern()` returns the pooled copy.

**Q: Why are passwords stored in `char[]` instead of `String`?**
Because strings are immutable (and possibly in the pool), a password string **stays in memory until garbage collection** and could show up in a memory dump. You can overwrite a `char[]` with zeros (`Arrays.fill(pwd, '\0')`) as soon as you're done with it. For example, `JPasswordField.getPassword()` returns `char[]`.

**Q: Can a String be changed using reflection?**
Before Java 9, yes, by calling `setAccessible(true)` on the `value` field. That's a hack that breaks the pool and hash guarantees. Since Java 9's module system (and strictly from Java 16/17 onward), access to `java.lang` internals is blocked by default and throws `InaccessibleObjectException` unless the JVM is started with `--add-opens`.

**Q: Is `final String s` the same as an immutable String?**
No. `final` means the **reference** can't be reassigned. Immutable means the **object** can't be changed. A `String` object is always immutable. `final` only additionally stops the variable `s` from pointing at another string.

**Q: How do you make your own class immutable?**
Follow the same rules `String` follows: make the class `final`, make all fields `private final`, provide no setters, make defensive copies of mutable inputs and outputs, and return new objects instead of modifying `this`.
