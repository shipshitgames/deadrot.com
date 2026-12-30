import { SignIn } from "@clerk/nextjs";

import { authEnabled } from "@/lib/access";

export const metadata = { title: "Sign in" };

export default function SignInPage() {
  return (
    <main className="page-gutter grid min-h-screen place-items-center pb-16 pt-24">
      {authEnabled ? <SignIn /> : <p className="text-lg text-muted-foreground">Sign-in is not configured yet.</p>}
    </main>
  );
}
